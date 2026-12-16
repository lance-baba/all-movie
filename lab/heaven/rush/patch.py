from pathlib import Path
def patch(lab,main,code):
    def src(name):return Path(__file__).with_name(name+'.cpp.in').read_text()
    main=main.replace('int main(',src('staging')+'\nint main(').replace(' realm();commit();',' realm();courts();commit();')
    main=main[:main.index(' camera(cam,cam+gaze')]+src('move')+main[main.index(' return {p,d,bank};'):]
    main=main.replace('spineAt(T,.5*i)','passage(T).pt(spineAt(T,.5*i))')
    code=code[:code.index('V spineAt(')]+src('spine')+code[code.index('void riverDragon'):]
    code=code.replace('pulse(9.43,.82,t)','pulse(10.32,.76,t)')
    code=code.replace('  return a+V(sign*', '''  if(flock==2){
   float age=t-8.86-.05*abs(j),scatter=ease(-.1,1.8,age),side=j<0?-1:1;
   return V(6+3*j+side*scatter*(24+9*hash2(i,8)),51+4*sin(i*3.71)+age*1.7+scatter*(14+15*hash2(i,4)),-276+age*8+abs(j)*2.41);
  }
  return a+V(sign*''').replace('5*t+.61*j,V(-sign*14,0,6)','5*t+.61*j,craneAt(t-.04,i)-craneAt(t+.04,i)')
    air=lab/'air.h'
    air.write_text(src('wake')+air.read_text().replace('float b=cloud(p)','float b=cloud(p)+displaced(p)'))
    return main,code
