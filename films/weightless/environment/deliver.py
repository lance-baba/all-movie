"""Assemble the new takes with the original forest and sunset. No retiming."""
from probe import *
from PIL import Image
from meter import evaluate
from io import BytesIO
import base64

def load(file):
    return json.loads(file.read_text())
def uri(b):
    return base64.b64encode(b).decode('ascii')
def portrait(p):
    with Image.open(p) as im:
        check(im.size==(1088,544),'wrong gate')
        return im.transpose(Image.Transpose.ROTATE_270).crop((2,64,542,1024))
def atlas(versions,w,h,quality):
    # A single texture per second. Both sides always address the same frame.
    textures=[]
    for j in range(0,len(versions[0]),12):
        image=Image.new('RGB',(w*3*len(versions),h*4))
        for side,v in enumerate(versions):
            for k in range(12):
                pic=portrait(v[j+k]).resize((w,h),Image.Resampling.LANCZOS)
                image.paste(pic,((k%3*len(versions)+side)*w,k//3*h))
        buf=BytesIO()
        image.save(buf,'WEBP',quality=quality,method=3)
        textures.append(uri(buf.getvalue()))
    return json.dumps(textures,separators=(',',':'))

def verify(exe,source,takes,spot,old,audio):
    rec=load(source/'probes.json')
    check(rec['binding']==ready(exe) and sha(here/'probe.py')==rec['code'],'unbound pilot')
    baseline=load(film/'trial-report.json')
    check(sha(audio)=='80cfa5a30bb4ecaff963e884ee02d07a40a52c4b0aad41dbb9444ca8e3cad915','changed music')
    results=load(spot/'spot.json')
    check(results['proof']==sha(source/'probes.json'),'unbound native checks')
    records={}
    for tag in ['controls2','controls3','controls4','adaptive4','trial2','trial3','trial4']:
        wd=takes/tag
        row=load(wd/'record.json')
        check(row['proof']==results['proof'] and row['script']==sha(here/'roll.py'),'unbound take')
        check(row['rate']==12 and row['name']==list(regions)[int(tag[-1])-2],'timeline')
        for path,digest in row['files'].items():check(sha(wd/path)==digest,'picture changed')
        if tag.startswith('controls'):check(len(row['delta'])==6 and min(row['delta'].values())>0,'controls')
        if tag.startswith('trial'):
            check(len(row['files'])==60 and row['width']==1088,'cadence')
            check(set(row['files'])=={str(i)+'.ppm' for i in range(60)},'take coverage')
            if row['adaptive']:check(tag=='trial4' and records['adaptive4']['qualified'] and row['spp']==49,'water gate')
            check(row['spp']>=rec['sets'][row['name']]['tiers']['selected'],'tier')
            native=results['sets'][row['name']]
            check(native['frames']==rec['sets'][row['name']]['frames'],'native timing')
            check(native['within_budget'] and len(native['compared'])==len(native['reference'])==3,'native quality')
            pairs=[(rgb(wd/f'{k}.ppm'),rgb(spot/row['name']/f'{k}.ppm')) for k in native['frames']]
            metrics=evaluate(row['name'],pairs)
            check(metrics==native['measurements'] and all(x<=1.55 and y<=11 and z<=2 for x,y,z in metrics.values()),'native recheck')
            for k,digest,ref in zip(native['frames'],native['compared'],native['reference']):
                check(sha(wd/f'{k}.ppm')==digest and sha(spot/row['name']/f'{k}.ppm')==ref,'spot drift')
        records[tag]=row
    before=[];after=[]
    for i,(a,b) in enumerate(load(film/'cut-plan.json')['cuts']):
        check(len(after)*2==a,'time gap')
        prior=baseline['records'][i]['trial']['files']
        for k in range((b+1-a)//2):
            src=old/('trial'+str(i))/(str(k)+'.ppm')
            check(sha(src)==prior[src.name],'original shot changed')
            before.append(src)
            after.append(src if i not in [2,3,4] else takes/f'trial{i}'/src.name)
    check(len(after)==len(set(map(sha,after)))==348,'duplicate or missing frame')
    check(all((sha(x)==sha(y))==(k<72 or k>=252) for k,(x,y) in enumerate(zip(before,after))),'replacement range')
    report=dict(study=rec['binding'],probes=rec,records=records,spots=results,previous=sha(film/'trial-report.json'),audio=sha(audio))
    return before,after,report

def master(frames,audio,site):
    movie=site/'flight.mp4'
    with sp.Popen(['ffmpeg','-v','error','-f','image2pipe','-framerate','12','-vcodec','ppm','-i','-','-i',str(audio),
        '-vf','transpose=1,crop=540:960,format=yuv420p,hqdn3d=1.8:1.2:2.1:1.6',
        '-c:v','libx264','-threads','3','-preset','slow','-crf','17','-g','36','-force_key_frames','3,6,11,16,21,26',
        '-profile:v','high','-level','3.1','-c:a','copy','-t','29','-movflags','+faststart',str(movie)],stdin=sp.PIPE) as proc:
        for f in frames:proc.stdin.write(f.read_bytes())
        proc.stdin.close()
        check(proc.wait()==0,'encode')
    streams=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,duration,avg_frame_rate,nb_frames,channels','-of','json',movie]))['streams']
    v,a=streams
    check((int(v['nb_frames']),v['avg_frame_rate'],v['width'],v['height'],v['codec_name'],a['codec_name'],a['channels'])==(348,'12/1',540,960,'h264','aac',2),'streams')
    check(float(v['duration'])==float(a['duration'])==29,'duration')
    sp.run(['ffmpeg','-xerror','-loglevel','error','-i',movie,'-f','null','-'],check=True)
    portrait(frames[72+30]).save(site/'cover.jpg',quality=93,optimize=True)
    return streams
def pages(before,after,site,audio):
    template=(film/'watch.html').read_text()
    template=patch(template,'<a href="../">静帧分镜</a>','<a href="compare.html">新旧对照</a><a href="../landscapes/">高清静帧</a>')
    template=patch(template,'V10 RC1 动态试拍','V10 RC1 · 环境修订试拍')
    template=patch(template,'W E I G H T L E S S','WEIGHTLESS　·　R2')
    template=patch(template,'Uint8Array.from(atob(data),c=>c.charCodeAt(0))','decode(data)')
    template=patch(template,'function unpack','function decode(data){const a=atob(data),b=new Uint8Array(a.length);for(let i=0;i<a.length;i++)b[i]=a.charCodeAt(i);return b}\nfunction unpack')
    template=patch(template,'</style>',"""
#jump{display:flex;gap:7px;margin:14px 0;flex-wrap:wrap}
#jump button{border:1px solid #3a504f;min-height:40px;border-radius:6px;background:#132425;color:#d2dedb;flex:1;font-size:14px}
#jump button[aria-current=true]{color:#ffdfa5;border-color:#bf985d;background:#423621}
nav{gap:10px 18px}p{margin-bottom:12px}small{margin-top:14px}
@media(max-width:720px){figure{max-width:39svh}article{padding:10px 16px 14px}header{letter-spacing:.15em}nav{gap:8px 12px}nav a{font-size:13px}h1{font-size:27px}#jump{margin:10px 0}nav{padding-top:12px}}
</style>""")
    template=patch(template,'直接打开 MP4','打开 MP4')
    template=patch(template,'<nav>',"""<div id="jump"><button data-at="0">森林</button><button data-at="6">雪山</button><button data-at="11">沙海</button><button data-at="16">群岛</button><button data-at="21">云顶</button></div><nav>""")
    template=patch(template,'</script>',"""
const marks=Array.from(document.querySelectorAll('#jump button'));
for(const btn of marks)btn.onclick=()=>{
 const start=Number(btn.dataset.at)
 function go(){player.currentTime=start;player.play().catch(()=>message('请点下方备用链接'))}
 if(player.readyState>0)go();else player.addEventListener('loadedmetadata',go,{once:true})
}
function sync(){let s=player.currentTime,n=s>=26?0:marks.filter(x=>Number(x.dataset.at)<=s).length-1;marks.forEach((b,i)=>b.setAttribute('aria-current',String(i===n)))}
player.addEventListener('timeupdate',sync);sync()
</script>""")
    def html(file,screen,extra,link,label,script):
        page=template.replace('@@SCREEN@@',screen).replace('@@AUDIO@@',extra).replace('@@LINK@@',link).replace('@@LABEL@@',label).replace('@@LOAD@@',script)
        (site/file).write_text(page)
    html('index.html','<video id="media" controls playsinline webkit-playsinline preload="metadata" poster="cover.jpg"></video>','','frames.html','备用播放器',
       "player.src=unpack('"+uri((site/'flight.mp4').read_bytes())+"','video/mp4');")
    player="""const ctx=document.querySelector('canvas').getContext('2d');
const sheets=ATLAS,cache=new Map();
function getSheet(n){
 if(!cache.has(n)){let im=new Image;im.src='data:image/webp;base64,'+sheets[n];cache.set(n,im)}
 return cache.get(n)
}
let last=-1;
function draw(){let i=Math.min(347,Math.floor(player.currentTime*12)),k=i%12,n=Math.floor(i/12),im=getSheet(n);
if(n<28)getSheet(n+1);
for(const key of cache.keys())if(Math.abs(n-key)>1)cache.delete(key);
if(last!==i && im.naturalWidth){ctx.drawImage(im,k%3*270,Math.floor(k/3)*480,270,480,0,0,270,480);last=i}
requestAnimationFrame(draw)}
draw();
""".replace('ATLAS',atlas([after],270,480,79))
    player+="player.src=unpack('"+uri(audio.read_bytes())+"','audio/mp4');"
    html('frames.html','<canvas width="270" height="480"></canvas>','<audio controls id="media"></audio>','./','标准播放器',player)
    clip=site.parent/'cut.m4a'
    sp.run(['ffmpeg','-loglevel','error','-y','-ss','6','-i',audio,'-t','15','-af','afade=t=in:d=0.12,afade=t=out:st=14.7:d=0.3','-c:a','aac','-b:a','160k',clip],check=True)
    html=(here/'split.html').read_text().replace('@@AUDIO@@',uri(clip.read_bytes())).replace('@@DATA@@',atlas([before[72:252],after[72:252]],324,576,83))
    (site/'compare.html').write_text(html)
def deliver(exe,source,takes,spot,old,audio,site):
    before,after,report=verify(exe,source,takes,spot,old,audio)
    site.mkdir()
    report['delivery']={name:sha(here/name) for name in ('deliver.py','spot.py','split.html','review_player.py','audit_motion.py')}
    report['streams']=master(after,audio,site)
    pages(before,after,site,audio)
    report['files']={f.name:sha(f) for f in site.iterdir()}
    (site.parent/'report.json').write_text(json.dumps(report,indent=2)+'\n')
if __name__=='__main__':deliver(*[Path(x).resolve() for x in sys.argv[1:]])
