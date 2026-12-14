"""Checks in addition to the unchanged evidence rules of the V09 route."""
import math
from pathlib import Path
from common import VERSION, SWITCHES, inputs, need, read, settings, sha, verify_release

BAKE=("mesh.bin","volume.bin","volume.cfg")


def identity(folder, reference):
    result={k:sha(folder/k) for k in BAKE}
    need(all(value==reference[k] for k,value in result.items()),"different geometry or lighting")
    return result


def check_study(root, stage, version):
    cfg=settings(root)
    lock=read(root/"lock.json")
    need(lock["release"]==version and lock["files"]==inputs(root),"different workflow or unlocked input")
    if stage=="setup":
        return
    from PIL import Image
    proof=read(root/"review/proof.json")
    for name,h in proof.items():
        need(sha(root/name)==h,"stale proof "+name)
    audit=read(root/"review/render.json")
    need(audit["lock"]==proof["lock.json"],"different capture")
    poses=read(root/"review/poses.json")
    need("review/poses.json" in proof and "review/phone.webp" in proof,"missing poses or mobile")
    for name in ("on","hero","side",*SWITCHES):
        need(len(poses[name])==11 and all(map(math.isfinite,poses[name])),"bad camera")
        if name!="side":
            need(poses[name]==poses["on"],"changed pose, sun or exposure")
        f="review/daylight-"+name+".webp"
        need(f in proof,"unbound picture")
        with Image.open(root/f) as im:
            width=cfg["width" if name=="hero" else "controlWidth"]
            need(im.size==(width,width//2),"wrong resolution")
    need(poses["on"]!=poses["side"],"identical cameras")
    need(set(audit["sets"]["daylight"])>=set(BAKE),"incomplete bake")
    if stage=="art":
        need(sha(root/"scene.h")!=sha(Path(__file__).parent/"template/scene.h"),"calibration set only")
        need((root/"REVIEW.md").read_text().strip() and
             "静帧自审草稿" not in (root/"REVIEW.md").read_text(),"unfinished self review")


def library(root, cfg, result, sets):
    need(cfg["features"],"empty feature list is not a library upgrade")
    for feature in cfg["features"]:
        reviews=read(root/result["reuse"][feature])
        need(reviews["feature"]==feature and reviews["digest"]==result["digest"],"wrong reuse evidence")
        tested=set(cfg["samples"][feature].values())
        need(tested<=sets.keys(),"undeclared scene")
        need(len({sets[name]["mesh.bin"] for name in tested})>=2,"need two distinct meshes")
        for name in tested:
            entry=reviews["sets"][name]
            need(entry["mesh"]==sets[name]["mesh.bin"] and entry["speed"]==1 and
                 entry["passed"] is True and entry["reviewer"].strip() and
                 entry["feedback"].strip(),"missing 1x review for "+name)


def check95(root,stage,cfg,lock):
    release=verify_release()
    need(cfg.get("workflow")==lock.get("workflow")==VERSION and lock["release"]==release,
         "V9.5 profile and release must match")
    if cfg.get("media")=="stills":
        check_study(root,stage,release)
        return
    study=(root/cfg["study"]).resolve()
    # A custom multi-set study uses the normal still/art checks already
    # performed by before_motion. The starter also verifies its pinned driver.
    if read(study/"profile.json").get("workflow")==VERSION:
        check_study(study,"art",release)
    if stage=="plan":
        return
    result=read(root/"review/results.json")
    captures=read(study/"review/render.json")["sets"]
    match=read(root/result["technical"]["geometry"])
    need(match["lock"]==result["lock"] and match["proof"]==lock["proof"],"stale geometry record")
    for name,rec in captures.items():
        need(all(match["sets"][name][k]==rec[k] for k in BAKE),"different motion inputs")
    if stage in ("release","library"):
        report=read(root/result["technical"]["rough"])
        need(report["speed"]==1 and report["shots"] and report["observations"].strip()
             and report["fps"]==24 and report["frames"]>0
             and len(report["video"])==64 and len(report["edl"])==64,
             "missing rough review")
        for key in ("normal_speed_review","art_direction"):
            need(result[key]["digest"]==result["digest"],"different delivery")
    if stage=="library":
        library(root,cfg,result,captures)
