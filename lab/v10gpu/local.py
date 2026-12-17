"""Model-independent local launcher. Installs dependencies only with --setup."""
import os,sys,subprocess,venv,argparse
from pathlib import Path
folder=Path(__file__).resolve().parent
home=Path.home()/'V10GPU'
env=home/'venv371'
exe=env/('Scripts/python.exe' if os.name=='nt' else 'bin/python')
parser=argparse.ArgumentParser()
parser.add_argument('--setup',action='store_true')
args,extra=parser.parse_known_args()
if args.setup:
    if not exe.exists():venv.create(env,with_pip=True)
    subprocess.run([exe,'-m','pip','install','--only-binary=:all:','-r',folder/'requirements.txt'],check=True)
if not exe.exists():sys.exit('Run this script once with --setup')
llvm=Path(os.environ.get('ProgramFiles','C:/Program Files'))/'LLVM/bin/LLVM-C.dll'
if os.name=='nt' and llvm.exists():
    os.environ.setdefault('DRJIT_LIBLLVM_PATH',str(llvm))
    os.environ['PATH']=str(llvm.parent)+os.pathsep+os.environ['PATH']
sys.exit(subprocess.call([exe,'-B',folder/'bench.py',*extra]))
