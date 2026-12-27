import json,base64
from pathlib import Path
from playwright.sync_api import sync_playwright
with sync_playwright() as w:
    browser=w.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
    page=browser.new_page(viewport={'width':390,'height':844})
    data_uri=base64.b64encode(Path("demo.mp4").read_bytes()).decode()
    page.set_content(f'<video muted playsinline width="390" src="data:video/mp4;base64,{data_uri}"></video>')
    page.wait_for_selector('video')
    data=page.evaluate('''async () => {
    const v=document.querySelector('video')
    v.pause(); v.currentTime=0;v.playbackRate=1
    let start=performance.now()
    await v.play()
    await new Promise((ok,fail)=>{v.onended=ok;v.onerror=fail;setTimeout(()=>fail('timeout'),34000)})
    const q=v.getVideoPlaybackQuality()
    return {time:v.currentTime,rate:v.playbackRate,elapsed:(performance.now()-start)/1000,
            dropped:q.droppedVideoFrames,total:q.totalVideoFrames,platform:'Chromium Linux embedded video, 390x844'}
    }''')
    print(data)
    assert data['time']==28 and data['rate']==1 and 26<data['elapsed']<33
    Path('review/playback.json').write_text(json.dumps(data,indent=2)+'\n')
    browser.close()
