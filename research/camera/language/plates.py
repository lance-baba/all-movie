from pathlib import Path
from playwright.sync_api import sync_playwright
import subprocess
doc='<body style="margin:0;width:1000px;background:#eee">'
for p,file,nums in [('a','shake-shake-720',[12,47,76,98,122,135,142,154,168,189,207,217,237,245,252,269,291,299,304,313,334,366,386,398,414,432,461]),('b','key-echo-720',[128,160,224,288,328])]:
    subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-i','/workspace/motion/films/'+file+'/film.mp4','-vf',"select='"+'+'.join('eq(n,%s)'%n for n in nums)+"'",'-fps_mode','passthrough','-q:v','2',p+'_%03d.jpg'],check=True)
    for i,n in enumerate(nums):
        f=p+str(n)+'.jpg'
        Path(p+'_%03d.jpg'%(i+1)).replace(f)
        doc+='<div style="display:inline-block;text-align:center;font:14px monospace;width:100px"><img style="width:98px;display:block" src="'+f+'">'+f[:-4]+'</div>'
Path('scan.html').write_text(doc)
with sync_playwright() as pw:
    b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox','--disable-dev-shm-usage'])
    page=b.new_page(viewport={'width':1000,'height':770}); page.goto(Path('scan.html').resolve().as_uri()); page.screenshot(path='scan.png',full_page=True);b.close()
