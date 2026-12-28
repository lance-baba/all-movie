import fitz
from pathlib import Path
from notes import *
D=fitz.open('lens-research-P0-P3.pdf')
print('pages, bookmarks, references',len(D),len(D.get_toc()),len(set(l['uri']for p in D for l in p.get_links()if l['kind']==fitz.LINK_URI)))
for i,p in enumerate(D,1):
 seen=[];gaps=[]
 for span in p.get_texttrace():
  for cp,gid,_,r in span['chars']:
   if gid==0: print('missing',cp,chr(cp))
   if r[0]<0 or r[2]>480 or r[1]<0 or r[3]>830:print('off',i,r)
   assert gid>0
 for x0,y0,x1,y1,txt,*_ in p.get_text('words'):
  if x1>455 or x0<17: print('margin',i,txt,x0,x1)
 for l in p.get_links():
  if l['kind']==fitz.LINK_GOTO: assert 0<=l['page']<=27
  else: assert l['uri'] in {q[-1] for q in refs}
 p.get_pixmap().save('p%d.png'%i)
assert not fitz.TOOLS.mupdf_warnings()
for start in (1,9,17,25):
 doc=fitz.open();b=doc.new_page(width=4*211,height=2*365.2 if start<25 else 365.2)
 for j in range(min(8,29-start)):
  x=(j%4)*211;y=(j//4)*365.2
  b.show_pdf_page(fitz.Rect(x,y,x+210,y+364),D,start+j-1)
 b.get_pixmap().save('pr%d.png'%start)
