"""Exercise the real local service, with an isolated temporary Chromium profile."""
from pathlib import Path
from playwright.sync_api import sync_playwright
import hashlib,io,json,socket,urllib.request,zipfile,time
client=urllib.request.build_opener(urllib.request.ProxyHandler({}))
ip=socket.gethostbyname(socket.gethostname())
assert ip.startswith(('172.','192.168.','10.'))
origin='http://'+ip+':3000/sofa-cn/'
def get(path,part=None):
    req=urllib.request.Request(origin+path,headers={'Range':'bytes='+part} if part else {})
    with client.open(req,timeout=8) as r:
        assert r.status==(206 if part else 200)
        return r.read(),r.headers
record=dict(environment='Linux Chromium, headless mobile viewport, local non-loopback HTTP. No physical iPhone or remote sign-in test.',hashes={},ranges={},errors=[])
for path,f in [('', 'watch/index.html'),('cover.jpg','watch/cover.jpg'),('credits.txt','CREDITS.md'),('script.txt','PUBLISH.md'),('post.txt','watch/post.txt'),('zh.srt','zh.srt'),('film.mp4','film.mp4'),('download.mp4','film.mp4')]:
    data,headers=get(path)
    assert data==Path(f).read_bytes()
    record['hashes'][path]=hashlib.sha256(data).hexdigest()
    if path.startswith('download') or path.endswith('.zip'):assert 'attachment' in headers['Content-Disposition']
    if path.endswith('mp4'):
        assert headers['Content-Type']=='video/mp4'
        for segment,sub in [('0-1',data[:2]),('500000-500409',data[500000:500410]),('-90',data[-90:])]:
            part,h=get(path,segment)
            assert part==sub and h['Accept-Ranges']=='bytes'
            record['ranges'][path+' '+segment]=h['Content-Range']
archive,headers=get('sofa-cn.zip')
assert 'attachment' in headers['Content-Disposition'] and headers['Content-Type']=='application/zip'
zipnames={'sofa-zh-720p.mp4':'film.mp4','cover.jpg':'watch/cover.jpg','发布文案.txt':'watch/post.txt','zh.srt':'zh.srt','剧本和发布说明.md':'PUBLISH.md','CREDITS.md':'CREDITS.md'}
with zipfile.ZipFile(io.BytesIO(archive)) as z:
    assert z.testzip() is None and set(z.namelist())==set(zipnames)
    for name,saved in zipnames.items():
        assert z.read(name)==Path(saved).read_bytes()
assert get('sofa-cn.zip','-128')[0]==archive[-128:]
record['archive']={'size':len(archive),'sha256':hashlib.sha256(archive).hexdigest(),'file_count':len(zipnames)}
print('Verified six-file archive, hashes, downloads and byte ranges',flush=True)
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path='/usr/bin/chromium',headless=True,args=['--proxy-server=direct://','--disk-cache-size=2097152','--disable-background-networking'])
    page=browser.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
    page.on('pageerror',lambda x:record['errors'].append(str(x)))
    page.goto(origin,wait_until='domcontentloaded',timeout=15000)
    page.wait_for_function("document.querySelector('video').readyState>=1",timeout=10000)
    record['responsive']=[]
    for w,h in [(320,568),(844,390),(390,844)]:
        page.set_viewport_size(dict(width=w,height=h))
        dims=page.evaluate("()=>{let el=document.querySelector('video').getBoundingClientRect();return [innerWidth,document.documentElement.scrollWidth,el.top,el.bottom,el.width]}")
        assert dims[0]==dims[1] and dims[2]>=0 and dims[3]<=h+1,dims
        record['responsive'].append(dims)
    page.screenshot(path='review/phone.jpg',full_page=True,quality=83)
    page.locator('[data-copy="post"]').tap()
    page.wait_for_function("!document.getElementById('feedback').hidden")
    record['copy_title']=page.locator('#feedback').inner_text()
    page.locator('[data-copy="pin"]').tap()
    record['copy_comment']=page.locator('#feedback').inner_text()
    page.evaluate("window.scrollTo(0,0)")
    page.evaluate("()=>{window.mv=document.querySelector('video');mv.addEventListener('error',()=>window.issue=mv.error.code)}")
    record['jumps']=[]
    for i in [1,2,3,0]:
        btn=page.locator('nav button').nth(i)
        dest=float(btn.get_attribute('data-at'))
        btn.tap()
        page.wait_for_function("v=>!mv.paused && !mv.seeking && mv.currentTime>v+.12 && mv.currentTime<v+2",arg=dest,timeout=8500)
        record['jumps'].append(page.evaluate('mv.currentTime'))
    record['audio_track']=page.evaluate("()=>[mv.muted,mv.volume,mv.webkitAudioDecodedByteCount]")
    assert record['audio_track'][0]==False and record['audio_track'][1]>0
    start=time.monotonic()
    print('Running 1x through the final frame',record['jumps'],flush=True)
    page.wait_for_function("mv.ended || !!window.issue",timeout=78000)
    record['elapsed']=time.monotonic()-start
    record['playback']=page.evaluate("()=>[mv.currentTime,mv.videoWidth,mv.videoHeight,mv.playbackRate,mv.ended,mv.getVideoPlaybackQuality().droppedVideoFrames]")
    assert record['playback'][:5]==[60,720,1280,1,True] and 56<record['elapsed']<74
    record['decoded_audio']=page.evaluate('mv.webkitAudioDecodedByteCount')
    assert record['decoded_audio']>0
    page.goto(origin+'film.mp4',wait_until='domcontentloaded')
    page.wait_for_function("document.querySelector('video')?.readyState>=1",timeout=9000)
    page.evaluate("()=>{let movie=document.querySelector('video');movie.currentTime=56.7; movie.muted=true; movie.play()}")
    page.wait_for_function("document.querySelector('video').currentTime>56.83",timeout=8000)
    record['direct_seek']=page.evaluate("document.querySelector('video').currentTime")
    browser.close()
assert not record['errors']
Path('review/playback.json').write_text(json.dumps(record,indent=2)+'\n')
print(record['playback'],record['direct_seek'])
