from pathlib import Path
import sys, tempfile, shutil, subprocess
here=Path(__file__).resolve().parent
root=here.parents[1];h=root/'lab/heaven';a=root/'lab/ascend'
sys.path.insert(0,str(h))
import lighting
def build(dst):
 lighting.verify()
 dst=Path(dst).resolve();dst.mkdir(exist_ok=True)
 with tempfile.TemporaryDirectory() as w:
    top=Path(w); b=top/'lab/heaven';b.mkdir(parents=True)
    for name in ('lab/daylight','lab/sky-gate','films','lib'):(top/name).symlink_to(root/name)
    for f in h.glob('*.h'):shutil.copy(f,b)
    sh=(h/'build').read_text()
    sh=sh[:sh.index('g++ -DJADE')]+'''cp lab/heaven/serene.in "$tmp/serene.h"
sed -i 's/airborne=0,riding=0,bank=0/airborne=wind::air(T),riding=wind::ride(T),bank=wind::bank(T)/;s/float sweep=0/float sweep=ease(16.68,17.56,T)/' "$tmp/runner.h"
''' +sh[sh.index('g++ -DJADE'):]
    (b/'build').write_text(sh)
    (b/'serene.in').write_text((root/'films/skyroad/serene.h').read_text())
    air=(h/'air.h').read_text().replace('352,AH=198','256,AH=144').replace('.000425','.000256').replace('p.y-258','p.y-72').replace('p.z-465','p.z+270').replace('p.y-323','p.y-85')
    air=air.replace('float sunlit=1;',"""
    // World-space spray follows both rising channels.
    if(p.y>207&&p.y<440&&p.z<-264&&p.z>-490){
      float rise=sat((p.y-218)/(176+(p.x<0?-19:19)));
      float ax=abs(p.x)-(61-31*sin(rise*PI*.86));
      float az=p.z+310+122*rise*rise-11*sin(rise*PI*1.72);
      float foam=expf(-.0017f*(ax*ax+az*az))*(.41+.75*fb(p.x*.14+p.z*.22,p.y*.24-T,4));
      airD+=.0062*foam;
    }
    float altar=(p-V(0,265,-172)).len();
    if(altar<50 && T<36){
      float f=expf(-.004*(altar-21)*(altar-21)-.003*(p.z+172)*(p.z+172));
      a.c=a.c+V(.004,.00065,.0001)*f*(a.tr*step*ease(26,29,T)*ease(36,32,T));
    }
    float sunlit=1;""")
    air=air.replace('float h=min(float(AZ)',"""if(t>900 && eye.x>180){
   c=mix(c,mist,ease(1040,1590,t)*ease(180,560,eye.x));
 }
 float h=min(float(AZ)""")
    (b/'air.h').write_text(air)
    # Keep a low cloud sea around the belly, avoiding the upper city.
    sh=sh.replace('p.y<175 || p.y>429 || (p.z>-554 && abs(p.x)<139)','p.y>149')
    (b/'kunshade.h').write_text((here/'skin.in').read_text())
    sh=sh.replace('g++ -DJADE', """sed -i '/^ if(k==LIGHT)return/i #include "kunshade.h"' "$tmp/core.h"
g++ -DJADE""")
    (b/'build').write_text(sh)
    main=(h/'main.cpp').read_text().split('int main(')[0]+(here/'world.in').read_text()
    (b/'main.cpp').write_text(main)
    subprocess.run(['bash',b/'build',dst],cwd=top,check=True)
if __name__=='__main__':build(sys.argv[1])
