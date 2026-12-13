from build import *
rig=(repo/'films/daylight09/rig.h').read_text()
code=(repo/'films/daylight09/resolve.cpp').read_text()
(d/'baseline.h').write_text(rig[rig.index('struct Pixel'):]+
 'V bend(V,float){return {};}\n'+code[code.index('constexpr int W='):code.index('int main(')].replace('constexpr int W=1280,H=640,limit=6;','constexpr int limit=6;'))
compile_cpp('probe/resolve.cpp','mix')
for i in sys.argv[1:] or ['4','2','3']:
 wd=d/'motion'/i
 for folder in ('fine','raw','pooled'):(wd/folder).mkdir(exist_ok=True)
 sp.run([d/'mix',i]+(['trial'] if os.getenv('TRIAL') else []),cwd=wd,check=True)
 if not os.getenv('TRIAL'):
  sp.run(['ffmpeg','-v','error','-y','-framerate','24','-start_number',str(120*int(i)),'-i','fine/%03d.ppm',
          '-frames:v','60','-vf','scale=out_color_matrix=bt709,format=yuv420p','-c:v','libx264','-threads','4',
          '-profile:v','high','-level:v','3.1','-preset','fast','-crf','16','-colorspace','bt709','-color_primaries',
          'bt709','-color_trc','bt709','-movflags','+faststart','out.mp4'],cwd=wd,check=True)
