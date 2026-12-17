"""Link studio-approved PNGs only, without baked text or post effects."""
from pathlib import Path
import sys, json, shutil
HERE=Path(__file__).resolve().parent
src,dest=map(Path,sys.argv[1:])
review=json.loads((HERE/'internal.json').read_text())
labels=[('剑开天门','群鹤惊起，剑光在门前合成一轮金环。'),('天河倒悬','飞过最后一座正立的屋脊，天河的另一端通往倒悬的宫阙。'),('对视','山壁上浮现出一道熟悉的金环。'),('天外有天','他终于看清，自己从哪里来。')]
dest.mkdir()
html="""<!DOCTYPE html><html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>一剑凌霄Ⅱ · 天外有天</title>
<style>
*{box-sizing:border-box}body{background:#07121b;color:#f5ecd7;margin:0;font-family:system-ui,sans-serif}
main{margin:auto;max-width:1440px;padding:5vw 4vw}header,footer,figcaption{display:flex;justify-content:space-between;align-items:baseline;gap:12px;flex-wrap:wrap}
header,footer{border-block:1px solid #31424b;padding:15px 0;color:#9cb1bf;font:13px/1.6 monospace;letter-spacing:.1em}
b,time,a{color:#eac387}h1,h2{font-family:STSong,Songti SC,serif;font-weight:500;margin:0}
h1{font-size:clamp(36px,6vw,84px);margin:5vh 0 1vh;letter-spacing:.07em}h1 small{font:15px system-ui;display:block;color:#d3ad74;letter-spacing:.22em;margin-bottom:12px}
h2{font-size:clamp(21px,3vw,32px)}p{color:#b0c1c9;font-size:15px;line-height:1.7;margin:8px 0}
figure{margin:32px 0 9vh}img{width:100%;height:auto;display:block;aspect-ratio:16/9;background:#101d29}figcaption{margin-top:17px}time{font:13px monospace;display:block;margin-bottom:8px}a{font-size:14px;text-underline-offset:5px}footer{margin-bottom:4vh}
@media(max-width:650px){figure>a{display:block;margin-inline:-4vw}figure{margin-bottom:6vh}}
</style><main><header><b>ALL MOVIE</b><span>一镜到底　/　静帧内审选辑</span></header>
<h1><small>一剑凌霄 Ⅱ</small>天外有天</h1><p>同一条航线上的四个时刻　·　点击画面查看原图</p>"""
for i,(f,(title,caption)) in enumerate(zip(review['selected'],labels,strict=True)):
    file=f'{f}-hero.png'
    shutil.copyfile(src/file,dest/file)
    t=int(f)/24
    html+=f'<figure><a href="{file}"><img alt="{title}" src="{file}" loading="{"eager" if not i else "lazy"}"></a><figcaption><div><time>{i+1:02}　/　{t:.2f} 秒</time><h2>{title}</h2></div><a href="{file}" download>下载原图 ↓</a></figcaption><p>{caption}</p></figure>'
html+='<footer><span>1600 × 900　/　纯代码三维渲染</span><a href="https://github.com/lance-baba/all-movie/tree/film/beyond-heaven/lab/beyond">制作记录 ↗</a><a href="../ascent-cloud/">第一部 ↗</a></footer></main></html>'
(dest/'index.html').write_text(html)
