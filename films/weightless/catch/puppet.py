def rig(file):
    s=file.read_text()
    def patch(a,b):
        nonlocal s
        assert s.count(a)==1,a
        s=s.replace(a,b)
    patch('const M shell','M shell')
    patch('void walker(Pose q){','#include "rig.h"\nvoid walker(Pose q){')
    a=s.index(' V xr(');b=s.index(' oval({0,-.05',a)
    s=s[:a]+''' Frame prev=F;F=who->basis;
 bool kid=who->young;
 shell=M(kid?0xffc112:0xf53813,FABRIC);
 sidecloth=M(kid?0xf38b03:0x9f1809,FABRIC);
 hem=M(kid?0xb9540b:0x671917,FABRIC);
 canvas=M(kid?0xa34a1c:0x42413a,FABRIC);
 pants=M(kid?0x303d57:0x30333c,FABRIC);
 '''+s[b:]
    patch('F=head;', '''if(kid){
    for(int i:{-1,1}){
     V s(i*.085,.64,.05);
     oval(s,{.048,.055,.051},hair,25,.09);
     pipe(s,s+V(i*.021,-.025,.03),.033,lemon,16);
     loft(s+V(i*.018,-.013,.026),s+V(i*(.076+.045*sin(8*t)),.062*sin(6*t)-.127,.226),.048,.026,hair,1,.18);
    }
   }
   F=head;''')
    patch('float lean=spread*.112f;', 'float lean=spread*.073f+who->look;')
    a=s.index('  V sh(');b=s.index('  loft(hp,knee',a)
    s=s[:a]+'''  sleeve(s,V(s*.192,.386,0));
  V hp(.086*s,-.065,0);
  float ang=who->knee*.73f+who->split*s*.54+.09*sinf(5*t+s);
  V knee=hp+V(s*(.107+.135*who->split),-cosf(ang),-sinf(ang)).unit()*.429;
  ang-=.26+who->knee*1.3+.13*lag;
  V ankle=knee+V(s*(.09+.07*lag),-cosf(ang),-sinf(ang)).unit()*.418;
 '''+s[b:]
    patch('if(j)quad(before0,before1,l,q,lemon);','if(j&&!kid)quad(before0,before1,l,q,lemon);')
    patch('i<185','i<246')
    patch('R(.017,.052)','R(.008,.026)')
    patch('R(.004,.012)','R(.003,.006)')
    patch('0xffc112','0xffab0c')
    patch('0xf53813','0xe53212')
    patch('0xa34a1c','0x724229')
    patch('i*(.076+.045*sin(8*t)),.062*sin(6*t)-.127,.226','i*(.046+.024*sin(8*t)),.044*sin(6*t)-.111,.153')
    patch('0,.206,.153','0,.206,.153')
    patch('i*.085,.64,.05','i*.071,.64,.05')
    patch('j*.046f,.258','j*.046f,.285')
    patch('j*.046f,.275','j*.046f,.298')
    return s
