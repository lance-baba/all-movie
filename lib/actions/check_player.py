"""Mobile viewport smoke test. No external network, media or browser profile."""
from io import BytesIO
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from PIL import Image, ImageStat
from playwright.sync_api import sync_playwright


def run(site):
    errors = []

    def serve(route):
        path = site/route.request.url.split('/')[-1]
        if path.is_file():
            mime = 'text/html' if path.suffix=='.html' else 'text/javascript'
            route.fulfill(path=path,content_type=mime)
        else:
            route.fulfill(status=204)

    with sync_playwright() as pw:
        browser = pw.chromium.launch(executable_path=shutil.which('chromium'),
                                     args=['--enable-unsafe-swiftshader','--disable-dev-shm-usage'])
        page = browser.new_page(viewport={'width':375,'height':810})
        page.set_default_timeout(12000)
        page.on('pageerror',lambda e:errors.append(str(e)))
        page.route('**/*',serve)
        page.goto('http://localhost/index.html')
        page.wait_for_selector('#props button')
        page.click('#play')
        contact = Image.new('RGB',(780,8*188))
        for i in range(8):
            page.locator('nav button').nth(i).click()
            page.eval_on_selector('#scrub','el=>{el.value=560;el.oninput()}')
            for j in range(3):
                page.locator('#props button').nth(j).click()
                assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
                assert page.locator('#scrub').input_value()=='560'
                frame = Image.open(BytesIO(page.locator('canvas').screenshot())).convert('RGB')
                assert max(ImageStat.Stat(frame).stddev)>6,(i,j)
                contact.paste(frame.resize((260,188)),(260*j,188*i))
        if len(sys.argv)>1:
            contact.save(sys.argv[1])
        page.click('#rate')
        page.click('#restart')
        page.wait_for_timeout(600)
        page.click('#play')
        assert 0<float(page.locator('#scrub').input_value())<500
        assert not errors,errors
        browser.close()
    print('PASS Chromium mobile viewport, 24 combinations, seek, restart and slow playback')


if __name__=='__main__':
    with tempfile.TemporaryDirectory() as tmp:
        site = Path(tmp)/'site'
        subprocess.run([sys.executable,Path(__file__).with_name('site.py'),site],check=True)
        run(site)
