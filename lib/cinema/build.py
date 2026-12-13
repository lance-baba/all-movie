"""Inject bounded material and volume hooks in the fixed V09 shader."""
import pathlib,os,subprocess as sp,sys
P=pathlib.Path
here=P(__file__).resolve().parent
base=here.parents[1]/'lab/daylight'
out=P(os.environ['D']).resolve()
out.mkdir(parents=True,exist_ok=True)
from verify import verify
pin=verify()
src=(base/'light.h').read_text()
def change(a,b):
 global src
 assert src.count(a)==1,a
 src=src.replace(a,b)
change('textMap[19]', 'textMap[64]')
change('V sky(V d){','V sky(V d){\n if(scene==4)return orbit(d);')
change('V haze(V c,float l){','V haze(V c,float l){if(scene!=2)return c;')
change(' if(k==WATER||',' if(!(flags&2)) surfaces(k,c,n,p);\n if(k==WATER||')
change('if(depth<2){\n V w','if(depth<2&&!(flags&4)){\n V w')
change('if(depth==0&&!leaf','if(!(flags&4)&&depth==0&&!leaf')
change(' V a=c*(amb+solar*lit);',''' if(scene==3){amb=amb*V(.162,.218,.283);solar=V(6.3,4.01,2.07);}
 if(scene==4){amb=amb*V(.17,.235,.32);solar=V(3.65,3.85,4.14);}
 if(!(flags&8))amb=amb+indirect(p+n*(stepSize*.73f))*(scene==2?.52f:scene==3?1.58f:1.85f);
 V a=c*(amb+solar*lit);''')
change('a=a*.58f+re','if(flags&1)re=V(.28,.42,.53);\n a=a*.58f+re')
change('return haze(refl*(V(.192', """if(scene==4)return inside*.961f+refl*(.055f+.37f*f);
 return haze(refl*(V(.192""")
change(' if(k==METAL){',""" if(scene==4){
  for(int side:{-1,1}){
   V light=side<0?V(-1.42,2.68,1.19):V(1.18,2.19,2.15);
   V dir=light-p;float r=dir.len();
   dir=(dir+ball()*.146f).unit();
   float cosine=sat(n.dot(dir));
   if(cosine>0&&!blocked(q,dir,r-.22f)){
    V key=side==1?V(2.66,1.68,.81):V(.29,.54,.82);
    V halfv=(dir-d).unit();
    a=a+(c*cosine+V((k==METAL?.58f:.048f)*powf(sat(halfv.dot(n)),46)))*key/(.69f+r*r);
   }
  }
 }
 if(k==METAL){""")
change('float film(float x)', '''// Single scattering through the actual window grilles.
V mist(V d){
 RTCRayHit h{};h.ray=ray(eye,d,30,1);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&h);
 float length=h.ray.tfar,ds=length/184,amount=0;
 for(int j=0;j<184;j++){
  V p=eye+d*((j+R())*ds);
  if(p.x>-5.9&&p.y<7.9&&!blocked(p,sun,24))amount+=ds;
 }
 return V(.010,.0064,.0028)*amount+V(.00044,.00076,.00125)*length;
}
float film(float x)''')
change(' col=V(film(',''' if(scene==3&&!(flags&16)){
  float px=(2*(i+.5f)/W-1)*scale,py=(.5f-(j+.5f)/H+shift)*scale;
  col=col+mist((f+a*px+b*py).unit())*exposure;
 }
 col=V(film(''')
change(" float u=(2*((i+", " seed=((1+i+j*W)*3173197103u)^((k*S+h+1)*2647529111u); R();R();\n float u=(2*((i+")
change("  col=col+mist", "  seed=(1+i+j*W)*3173197103u;\n  col=col+mist")
change(" float gr=(R()", " seed=(1+i+j*W)*2816233471u;\n float gr=(R()")
import hashlib
if hashlib.sha256(src.encode()).hexdigest()!=pin["tracer"]:raise ValueError("unapproved shader output")
(out/'tracer.h').write_text(src)
sp.run([sys.executable,base/'type.py',out],check=True)
sp.run([sys.executable,'letters.py'],check=True)
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(out),'-I'+str(here),'-I'+str(base),'main.cpp','-l:libembree4.so.4','-o',out/'lens'],check=True)
