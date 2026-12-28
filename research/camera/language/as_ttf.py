from fontTools.pens.cu2quPen import Cu2QuPen
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.ttLib import newTable
from fontTools.fontBuilder import FontBuilder
def convert(f,o):
 gs=f.getGlyphSet()
 glyfs={}
 for gn in f.getGlyphOrder():
  pen=TTGlyphPen(gs)
  gs[gn].draw(Cu2QuPen(pen,max_err=1.1,reverse_direction=True))
  glyfs[gn]=pen.glyph()
 f.sfntVersion='\x00\x01\x00\x00'
 del f['CFF ']
 if 'VORG' in f: del f['VORG']
 if 'maxp' in f:del f['maxp']
 fb=FontBuilder(font=f);fb.isTTF=True
 fb.setupGlyf(glyfs)
 fb.setupMaxp()
 f['post'].formatType=3.0
 f.save(o)
