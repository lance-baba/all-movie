import fitz,math
doc=fitz.open()
p=doc.new_page(width=556,height=192)
for i,f in enumerate(['NotoSansCJK-Regular','NotoSansCJK-Bold','NotoSerifCJK-Bold']):
 fname=f+'.otf'
 font=fitz.Font(fontfile=fname)
 p.insert_font(fontname='F'+str(i),fontfile=fname)
 p.insert_text((8,45+i*57),'中文「夹回来」  07.50  电影艺术',fontsize=30,fontname='F'+str(i))
doc.subset_fonts()
doc.save('test.pdf',garbage=4,deflate=True)
doc=fitz.open('test.pdf')
print(doc[0].get_text())
doc[0].get_pixmap().save("test.png")
