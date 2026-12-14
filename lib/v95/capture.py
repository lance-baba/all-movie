"""Render stills with the fixed core, one bake per study. No automatic approval."""
import os
from pathlib import Path
import subprocess as sp
import sys
import tempfile

import numpy as np
from PIL import Image
from common import CORE,ROOT,SWITCHES,gate,need,read,save,settings,sha


def capture(root, keep_bake=None):
    if keep_bake is not None:
        need(not keep_bake.exists(),"use a fresh bake directory")
    cfg=settings(root)
    gate(root,"setup")
    for name in ("review","SHA256SUMS"):
        need(not (root/name).exists(),"take already exists, preserve it and use a new directory")
    with tempfile.TemporaryDirectory(dir=root) as temp:
        d=Path(temp)
        code=(ROOT/"lab/qingling/camera.cpp").read_text()
        rig,sep,_=code.partition("Rig photograph(")
        need(sep and "struct Dolly" in rig,"missing camera rig")
        (d/"dolly.inc").write_text(rig)
        sp.run([sys.executable,CORE/"build.py"],cwd=root,env=dict(os.environ,D=str(d)),check=True)
        lens=d/"lens"
        sp.run([lens],cwd=d,check=True)
        sp.run(["node",CORE/"bake.mjs"],cwd=d,check=True)
        data={k:sha(d/k) for k in ("lens","volume.cfg","mesh.bin","volume.bin","letters","dolly.inc")}
        audit=dict(tracer=sha(d/"tracer.h"),lock=sha(root/"lock.json"),sets={"daylight":data})
        need(audit["tracer"]==read(CORE/"core.json")["tracer"],"wrong shader")
        out=d/"review"
        out.mkdir()
        row={"frames":{}}
        cameras={}
        for k,flag in {"hero":0,"side":0,"on":0,**SWITCHES}.items():
            main=k=="hero"
            width=cfg["width" if main else "controlWidth"]
            strata=cfg["strata" if main else "controlStrata"]
            pos=0.0 if k=="side" else 0.5
            raw=d/"view.ppm"
            sp.run([lens,str(width),str(strata),str(flag),str(pos),raw,"camera"],cwd=d,check=True)
            cameras[k]=list(map(float,(d/"camera").read_text().split()))
            data[k]=sha(raw)
            with Image.open(raw) as im:
                need(im.size==(width,width//2),"wrong dimensions")
                file=out/f"daylight-{k}.webp"
                im.save(file,lossless=True)
                row["frames"][k]=sha(file)
                if main:
                    im.resize((390,195),Image.Resampling.LANCZOS).save(out/"phone.webp",lossless=True)
                if k=="on":
                    on=np.array(im,dtype="f")
                if k in SWITCHES:
                    diff=np.abs(on-np.asarray(im,dtype="f"))
                    row[k]=[float(diff.mean()),float((diff.max(2)>3).mean())]
            raw.unlink()
        save(out/"metrics.json",{"daylight":row})
        save(out/"render.json",audit)
        save(out/"poses.json",cameras)
        pictures=sorted(out.glob("*.webp"))
        sums=d/"SHA256SUMS"
        sums.write_text("".join(sha(p)+"  review/"+p.name+"\n" for p in pictures))
        files=["review/"+p.name for p in out.iterdir()]
        proof={name:sha(d/name) for name in sorted(files)}
        proof.update({"lock.json":audit["lock"],"SHA256SUMS":sha(sums)})
        save(out/"proof.json",proof)
        gate(root,"setup")
        if keep_bake is not None:
            import shutil
            keep_bake.mkdir(parents=True)
            for key in ("volume.bin","mesh.bin","volume.cfg","letters","tracer.h","dolly.inc"):
                shutil.copyfile(d/key,keep_bake/key)
            save(keep_bake/"render.json",audit)
        out.rename(root/"review")
        sums.rename(root/"SHA256SUMS")
    gate(root,"stills")
    print("Technical stills only:",root/"review/daylight-hero.webp")
