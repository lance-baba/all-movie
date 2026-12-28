"""Build the owner's mobile watch and download page, with offline copy fallback."""
from pathlib import Path
from html import escape
base=Path('../sofa-hd/watch/index.html').read_text()
s=base.replace('720P 动作修订版','中文配音版').replace('720P　·　中文　·　01:00','720P　·　中文配音　·　01:00').replace('/sofa-720/','/sofa-cn/').replace('sofa-720.mp4','film.mp4')
s=s.replace('download="film.mp4"','download="sofa-zh-720p.mp4"').replace('下载 MP4','下载配音版 MP4').replace('回看片段','选段').replace('开价','开价').replace('干透了','看底色').replace('<a href="/sofa-60/">对比原版</a>','<a href="/sofa-cn/cover.jpg" download="cover.jpg">保存封面</a><a href="/sofa-cn/sofa-cn.zip" download>整包下载</a>').replace('<a href="/sofa-cn/credits.txt">制作与署名</a>','')
s=s.replace("querySelectorAll('button')","querySelectorAll('#jumps button')")
s=s.replace('</style>','''
main{grid-template-rows:auto auto auto;row-gap:22px;align-content:center;max-width:970px;grid-template-columns:auto minmax(300px,365px)}
figure{width:min(43vw,46svh,410px)}
.textbox{border-top:1px solid #ffffff20;margin-top:13px;padding-top:14px}
.textbox h2{font-size:13px;font-weight:500;color:var(--soft);letter-spacing:.1em;line-height:1.65;flex:1;margin:0}
.textbox .bar{display:flex;gap:12px;align-items:center;margin-bottom:6px}
.textbox p{font-size:15px;line-height:1.65;white-space:pre-wrap;overflow-wrap:anywhere;user-select:text}
.textbox button{background:none;border:0;color:var(--gold);padding:4px 0 4px 12px;min-height:35px;font-size:14px}
#title{font-weight:680}
#copy{color:#f6efe1}
#copy .tags{font-size:14px;line-height:1.55;color:#e9c58c}
#more{justify-content:start;gap:16px;font-size:13px;margin-top:5px}
.note{font-size:12px;line-height:1.65;color:var(--soft)}
#feedback{line-height:1.55;font-size:13px;color:var(--gold);margin-top:4px}
@media(max-width:760px),(max-height:630px) and (orientation:portrait){
 main{grid-template-columns:minmax(0,1fr);row-gap:13px}
 figure{width:min(100%,39svh)}.textbox{margin-top:7px;padding-top:8px}
 .alt{gap:23px}
}
@media(max-height:530px) and (orientation:landscape){
 main{row-gap:10px;grid-template-columns:auto minmax(0,440px);align-self:start}
 figure{width:47svh;align-self:start;position:sticky;top:14px}
 .meta{font-size:11px}.alt{gap:15px}
}
</style>''')
p=Path('watch/post.txt').read_text()
def line(section):
    return escape(p.split('【'+section+'】\n')[1].split('\n\n【')[0])
title=line('标题')
para,tags=line('正文').split('\n\n')
pin=line('置顶评论')
body=f'''<section class="textbox" aria-label="文案">
<div class="bar"><h2>快手发布文案</h2><button data-copy="post">复制文案</button></div>
<div id="post"><p id="title">{title}</p><p id="copy">{para}
<span class="tags">{tags}</span></p></div>
<div class="bar" style="margin:9px 0 0"><h2>置顶评论</h2><button data-copy="pin">复制评论</button></div>
<p id="pin">{pin}</p>
<p id="feedback" role="status" hidden></p>
</section>
<div class="alt" id="more"><a href="/sofa-cn/post.txt">文案全文</a><a href="/sofa-cn/credits.txt">素材署名</a><a href="/sofa-cn/script.txt">完整剧本</a></div>
<p class="note">原创动画 · AI 合成配音 · 仅供本人查看<br>发布时请标明 AI 生成内容，署名说明随整包附上。</p>'''
s=s.replace('</footer>',body+'\n</footer>')
s=s.replace('</script>', '''const feedback=document.getElementById("feedback")
for(const btn of document.querySelectorAll('[data-copy]')){
 btn.addEventListener('click',async()=>{
  const el=document.getElementById(btn.dataset.copy)
  const message=btn.dataset.copy==='pin' ? el.textContent :
    document.getElementById('title').textContent+'\\n'+document.getElementById('copy').textContent
  const done=()=>{feedback.hidden=false;feedback.textContent=btn.dataset.copy==='pin'?'置顶评论已复制':'标题、正文和话题已复制'}
  try{await navigator.clipboard.writeText(message);done()}
  catch{
   const sel=window.getSelection(),range=document.createRange()
   range.selectNodeContents(el);sel.removeAllRanges();sel.addRange(range)
   if(document.execCommand('copy')){sel.removeAllRanges();done()}
   else{feedback.hidden=false;feedback.textContent='请长按选中的文字复制'}
  }
 })
}
</script>''')
Path('watch/index.html').write_text(s)
