"""Offline local comparison. A CPU result never stands in for CUDA."""
import argparse,datetime,hashlib,json,os,platform,shutil,subprocess,sys,time,threading
from pathlib import Path
import numpy as np
from PIL import Image

HERE=Path(__file__).resolve().parent
SCENES=('bath','station','heaven')

def gpu():
    if not shutil.which('nvidia-smi'):return None
    try:
        info=subprocess.check_output(['nvidia-smi','--id=0','--query-gpu=name,driver_version,memory.total,memory.used,uuid',
                '--format=csv,noheader,nounits'],text=True,timeout=5).strip().split(', ')
        return dict(uuid=info[4],name=info[0],driver=info[1],total_MiB=int(info[2]),used_MiB=int(info[3]))
    except (OSError,ValueError,IndexError,subprocess.SubprocessError):return None

def compare(a,b):
    if a.shape!=b.shape or a.shape!=(360,640,3) or not np.isfinite([a,b]).all():
        raise ValueError('bad shape or nonfinite pixels')
    delta=np.abs(a.astype(float)-b)*255
    mae=float(delta.mean())
    tile=float(delta.reshape(9,40,16,40,3).mean(axis=(1,3,4)).max())
    return dict(mae=mae,worst40=tile,p99=float(np.percentile(delta,99)),
                numeric_match=mae<=1 and tile<=6),np.uint8(np.clip(delta*8,0,255))

def run(args,out):
    props=gpu()
    result=dict(status='HOLD',hardware=props,system=platform.platform(),python=sys.version,
        engine=hashlib.sha256((HERE/'engine.py').read_bytes()).hexdigest(),results={})
    def save():
        (out/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf8')
    save()
    try:
        if args.mode=='compare' and props is None:raise RuntimeError('No GPU 0 via nvidia-smi. Check NVIDIA driver. Use --mode cpu for CPU only.')
        for scene in SCENES:
            rows=result['results'][scene]={}
            for backend in (['cpu'] if args.mode=='cpu' else ['cpu','gpu']):
                mem=[]
                stopped=threading.Event()
                def sample():
                    while not stopped.is_set():
                        reading=gpu()
                        if reading:mem.append(reading['used_MiB'])
                        stopped.wait(.25)
                worker=threading.Thread(target=sample,daemon=True)
                if backend=='gpu':worker.start()
                start=time.perf_counter()
                try:
                    with (out/(scene+'-'+backend+'.log')).open('w') as log:
                        subprocess.run([sys.executable,'-B',HERE/'engine.py',backend,scene,out,str(args.runs)],
                          stdout=log,stderr=subprocess.STDOUT,check=True,env=dict(os.environ,CUDA_DEVICE_ORDER='PCI_BUS_ID',CUDA_VISIBLE_DEVICES=props['uuid'] if props else '0'))
                finally:
                    stopped.set()
                    if backend=='gpu':worker.join()
                row=json.loads((out/f'{scene}-{backend}.json').read_text())
                row.update(process_s=time.perf_counter()-start,peak_device_used_MiB=max(mem,default=None))
                if row['variant']!=dict(cpu='llvm_ad_rgb',gpu='cuda_ad_rgb')[backend]:raise RuntimeError('wrong backend')
                rows[backend]=row
                print(scene,backend,round(row['median_s'],4),'s',flush=True)
                save()
            if 'gpu' in rows:
                if rows['cpu']['sha256']!=rows['gpu']['sha256']:raise ValueError('geometry mismatch')
                metrics,diff=compare(*(np.load(out/f'{scene}-{k}.npy') for k in ('cpu','gpu')))
                rows.update(metrics)
                rows['speedup']=rows['cpu']['median_s']/rows['gpu']['median_s']
                Image.fromarray(diff).save(out/f'{scene}-diff8.png')
                save()
        if args.mode=='cpu':result['status']='CPU_ONLY'
        elif all(r['numeric_match'] for r in result['results'].values()):result['status']='NEEDS_VISUAL_REVIEW'
    except Exception as exc:
        result['error']=str(exc)
        raise
    finally:
        save()
        print(out/'summary.json',result['status'])
    return 3 if result['status']=='HOLD' else 0

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--mode',choices=['compare','cpu','doctor'],default='compare')
    p.add_argument('--runs',type=int,choices=range(3,31),default=5)
    p.add_argument('--out',type=Path,default=Path.home()/'V10GPU'/datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f'))
    args=p.parse_args()
    if args.mode=='doctor':
        import mitsuba as mi
        print(json.dumps(dict(gpu=gpu(),python=sys.version,variants=mi.variants(),version=mi.__version__),indent=2))
    else:
        args.out.mkdir(parents=True,exist_ok=False)
        sys.exit(run(args,args.out.resolve()))
