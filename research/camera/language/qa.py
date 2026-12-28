import fitz
from collections import Counter
D=fitz.open('camera-language-study.pdf')
print(len(D),len(D.get_toc()),sum(len(x.get_links()) for x in D));print(D[0].get_text()[:180])
for i in [0,1,2,3,4,5,6,7,8,9,10]:
 p=D[i]
 p.get_pixmap().save('proof%d.png'%(i+1))
 print(str(i+1),len(p.get_images()),len(p.get_links()),len(p.get_text()))
print(fitz.TOOLS.mupdf_warnings()[:170])
