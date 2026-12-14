"""Versioned inputs for the pure-code V9.5 workflow. No implicit lock updates."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
CORE = ROOT / "lib/cinema"
GATE = ROOT / "skills/cinematic/gate.py"
VERSION = "V9.5"
SWITCHES = {"reflection":1, "surface":2, "occlusion":4, "bounce":8}


def need(value, message):
    if not value:
        raise ValueError(message)


def sha(path):
    with path.open("rb") as file:
        return hashlib.file_digest(file,"sha256").hexdigest()


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def save(path, obj):
    path.write_text(json.dumps(obj, indent=2, ensure_ascii=False, allow_nan=False)+"\n", encoding="utf-8")


def gate(project, stage):
    subprocess.run([sys.executable,GATE,project,stage],check=True)


def verify_release():
    manifest = read(HERE/"release.json")
    need(manifest["version"]==VERSION and manifest["baseline"]=="V09","wrong workflow")
    for rel, digest in manifest["files"].items():
        need(sha(ROOT/rel)==digest,"release drift: "+rel)
    return sha(HERE/"release.json")


def inputs(root):
    files = {p.name:sha(p) for p in root.iterdir() if p.is_file() and
             (p.suffix in {".cpp",".h",".inc",".py",".hpp",".mjs",".js",".glsl"}
              or p.name in {"WORKSHEET.md","profile.json"})}
    for name in ("engine.h","green.h","model.h","light.h","tracer.h","dolly.inc"):
        need(not (root/name).exists(),"include shadows core: "+name)
    for name in ("main.cpp","shoot.py","materials.h","letters.py"):
        need(files[name]==sha(HERE/"template"/name),"driver changed: "+name)
    for p in (HERE/"release.json", ROOT/"lab/qingling/camera.cpp"):
        files[os.path.relpath(p,root)] = sha(p)
    return files


def settings(root):
    cfg = read(root/"profile.json")
    need(cfg["workflow"]==VERSION and cfg["media"]=="stills" and
         cfg["engine"]=="cinema-08-09","not a V9.5 daylight study")
    need(cfg["sets"]=={"daylight":2} and cfg["switches"]==SWITCHES,"wrong scene or switches")
    for field in ("width","controlWidth","strata","controlStrata"):
        need(type(cfg[field]) is int and cfg[field]>0,"bad "+field)
    need(cfg["width"]>=1280 and cfg["width"]>=cfg["controlWidth"]>=320 and
         cfg["width"]%2==cfg["controlWidth"]%2==0,"invalid image size")
    need(cfg["experiments"]==[], "use a separate research project for experimental rendering")
    return cfg


def freeze(root):
    release=verify_release()
    cfg=settings(root)
    need(not (root/"review").exists(),"archive this take and start a new directory")
    need((root/"WORKSHEET.md").read_text().strip(),"empty worksheet")
    save(root/"lock.json",dict(engine=cfg["engine"],workflow=VERSION,release=release,
                                core=sha(CORE/"core.json"),files=inputs(root)))
    gate(root,"setup")
