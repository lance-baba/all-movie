from playwright.sync_api import sync_playwright
import sys
url=sys.argv[1].rstrip('/')+'/'
with sync_playwright() as engine:
 b=engine.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
 p=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True,locale='en-US')
 p.goto(url+'?lang=en')
 p.wait_for_url('**/street/free-upgrade/',timeout=9000)
 p.wait_for_selector('#turn')
 assert p.locator('#title').inner_text()=='Free Upgrade'
 p.goto(url+'?lang=zh')
 assert p.locator('#title').inner_text()=='不能空着还'
 p.locator('#en').click()
 p.wait_for_url('**/street/free-upgrade/')
 p.goto(url+'free-upgrade/?lang=clean')
 assert p.locator('#clean').get_attribute('aria-pressed')=='true'
 assert not p.locator('#quote').is_visible()
 print('PASS legacy English URL, Chinese edition, English button and wordless landing')
 b.close()
