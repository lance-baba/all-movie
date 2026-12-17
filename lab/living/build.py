import hashlib,sys,tempfile,shutil,importlib.util
from pathlib import Path
here=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('torrent',here.parent/'torrent/build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
def build(dst):
    for record in (here/"inputs.sha256").read_text().splitlines():
        digest,path=record.split()
        if hashlib.sha256((here.parents[1]/path).read_bytes()).hexdigest()!=digest:
            raise ValueError("Recheck material routing and world hooks: "+path)
    with tempfile.TemporaryDirectory() as path:
        w=Path(path)
        for f in ('contact.in','gust.in'):shutil.copy(base.wake/f,w)
        s=(base.wake/'world.in').read_text()
        a,b=s.index(' // Overlapping breast'),s.index(' F=prev;',s.index(' // Overlapping breast'))
        s=s[:a]+(here/'bird.in').read_text()+s[b:]
        s=s.replace('V h=v+n*r,e=v-n*r*.67;', 'v=v+Z*(r*.51);V h=v+n*r-Z*(r*.47),e=v-n*r*.77-Z*(r*.38);')
        s=s.replace('glow(V(1.54,.18,.03)*((.26+1.1*l)*shade))','M(V(1.36,.24,.018)*((.36+1.1*l)*shade),47)').replace('glow(V(.82,.035,.006)*shade)','M(V(.92,.109,.019)*shade,47)')
        s=s.replace('(.024+.052*w)*(.25+l),shade>.64?white:hot','(.012+.033*w)*(.31+l),shade>.77?hot:red').replace('R(.43,1.12)','R(.76,1.56)').replace('R(.18,.71)','R(.25,.81)')
        s=s.replace('float ridge=7.5','float furrow=fb(dy*.73,dz*.42,4);float ridge=7.5').replace('.9*fold*(1-u)','(.38*fold+.97*(furrow-.5)+.44*sin(78*u+7*h+3*furrow))*(1-u)')
        s=s.replace('return V(0,axisY(z),z)+','radius+=ease(20,90,width)*(2.5*(fb(z*.066,13*cos(a),4)-.5)+.49*sin(64*a+fb(z*.07,14*cos(a),3)*4)*ease(1.6,2.25,abs(a)));return V(0,axisY(z),z)+')
        s=s.replace("wingEnd=sets[0].tri.size();", "wingEnd=sets[0].tri.size(); if(none_of(sets[0].mat.begin(),sets[0].mat.end(),[](M m){return m.k==47;}))abort();")
        # The mouth crease belongs to the continuous skin, not a tube crossing it.
        i=s.index('  // Mouth corner')
        s=s[:i]+s[s.index('  for(int layer=0;layer<2;',i):]
        s=s.replace('float ridge=7.5*expf(-4*u)', 'float ridge=7.5*expf(-4*u)-1.12*pulse(0,.052,u)-1.28*pulse(.084,.029,u)+.72*sin(16*t+14*u)*pulse(.22,.14,u)')
        s=s.replace('.45+.17*cos(33*u+2*sin(5*x))','.52+.33*cos(29*u+3*sin(5*x)+1.68*sin(19*x))')
        (w/'world.in').write_text(s)
        s=(base.wake/'skin.in').read_text()
        s=s.replace('float lit=sat(n.dot(sun));','''float mottling=fb(u*.45+w,v*.69+h,5);
 float crack=abs(fb(u*1.3+.69*w,v*1.71+.86*h,4)-.5);
 float scars=ease(.041,.007,crack)*ease(.51,.7,mottling);
 float chalk=ease(.57,.76,mottling+.21*(pore-.5));
 ink=mix(ink,V(.086,.153,.16),chalk*.62);
 ink=ink*(.74+.58*pore+.42*scars);
 n=(n+V(pore-.5,mottling-.5,fb(v*2.9,u*2,3)-.5)*.24).unit();
 float lit=sat(n.dot(sun));''')
        s=s.replace('*.26);','*.061);').replace('(.74,.24,.043)','(.35,.102,.016)').replace('return fog(light,d,t);','''float occl=blocked(p+n*.043,(n+Y*.84+Z*.22).unit(),3.6)?.48:1;
 light=light*occl+ink*(.39+.47*mottling)+V(.04,.079,.084)*scars;
 return fog(light,d,t);''')
        s=s.replace('float contraction=.57','float fibers=fb(95*a+grain,rad*8,5);iris=iris*(.54+.88*fibers);float contraction=.57').replace('contraction-.016,contraction+.016,rad','contraction-.036,contraction+.035,rad+.036*(fibers-.5)').replace('V(4)*glint','V(2)*glint+V(.095,.169,.213)*ease(.42,.78,fb(x*6,y*13,4))*pulse(.39,.18,y)')
        s=s.replace("spot*.79","spot*.26").replace("chalk*.62","chalk*.36").replace("*.061);","*.025);").replace("return fog(iris+", "iris=iris*(.31+.69*ease(.65,.14,y))*(.38+.62*ease(1.45,.84,rad));return fog(iris+")
        s=s.replace('float clock=T-26;', """float socket=hypotf((p.y-143-.04*(p.z+395))/7.6,(p.z+395)/14);
 float line=abs(1.0-socket);
 float crease=ease(.6,.1,line);
 float micro=fb(u*4,v*7,3);
 float wrinkle=.5+.5*sin(32*socket+6*h+1.6*micro+4*w);
 float skin=ease(2.9,1.12,socket);
 float diffuse=.43+.37*sat(n.y+.31)+.23*wrinkle+.12*micro;
 light=mix(light, V(.028,.062,.082)*diffuse+light*.22,skin*.86);
 light=light*(1-.45*crease)+V(.14,.185,.173)*powf(wrinkle,5)*skin*sat(n.y+.29)*.59;
 float clock=T-26;""")
        s=s.replace('(.35,.102,.016)*(wave','(.21,.067,.012)*ease(.71,2.45,socket)*(wave').replace('light=light*occl+ink*(.39+.47*mottling)+V(.04,.079,.084)*scars;', 'light=light*occl+(ink*(.27+.35*mottling)+V(.031,.052,.054)*scars)*(1-.84*skin);')
        s=s.replace('V(2)*glint','V(1.3)*glint').replace('iris=iris*(.31','iris=iris*(.67+.28*fb(x*33,y*28,4))*(.31')
        s=s.replace('return fog(light,d,t);',"""if(k==55&&p.z<-371&&p.y<137){
 float f=sat((p.z+520)/149);
 float angle=1.73+.082*sin(PI*f)+.035*f;
 float y=p.y-141+abs(p.x)*.735*tanf(angle-PI*.5);
 float strength=ease(1,.76,f)*ease(0,.12,f);
 float groove=pulse(0,.48,y);
 light=light*(1-.91*groove*strength)+V(.026,.049,.061)*pulse(-.95,.54,y)*strength;
 }
 return fog(light,d,t);""")
        (w/'skin.in').write_text((here/'skin.in').read_text()+s)
        old=base.wake
        try:
            base.wake=w
            base.build(dst)
        finally:base.wake=old
if __name__=='__main__':build(sys.argv[1])
