"""All Movie V9.5. Run from a trusted production checkout."""
import argparse
import shutil
import subprocess
import sys
from pathlib import Path
from common import CORE, HERE, ROOT, VERSION, SWITCHES, freeze, gate, need, read, save, sha, verify_release


def create(root,title):
    verify_release()
    need(title.strip() and not root.exists(),"give a title and a fresh directory")
    shutil.copytree(HERE/"template",root,ignore=shutil.ignore_patterns("__pycache__","*.pyc"))
    form=root/"WORKSHEET.md"
    form.write_text(form.read_text().replace("@TITLE@",title))
    save(root/"profile.json",dict(workflow=VERSION,engine="cinema-08-09",media="stills",
        sets={"daylight":2},width=1600,controlWidth=800,strata=4,controlStrata=3,
        switches=SWITCHES,experiments=[]))
    print("Edit WORKSHEET.md, scene.h and camera.h in",root)


def verify():
    digest=verify_release()
    subprocess.run([sys.executable,CORE/"verify.py"],check=True)
    for entry in read(HERE/"catalog.json")["references"]:
        gate(ROOT/entry["project"],entry["stage"])
    print("PASS",VERSION,digest)


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    sub=cli.add_subparsers(dest="cmd",required=True)
    sub.add_parser("verify")
    sub.add_parser("list")
    for key in ("new","lock","stills","match","check"):
        p=sub.add_parser(key)
        p.add_argument("directory",type=Path)
        if key=="new":p.add_argument("title")
        if key=="stills":p.add_argument("--keep-bake",type=Path)
        if key=="match":p.add_argument("export",type=Path)
        if key=="check":p.add_argument("stage",choices="setup stills art plan preview release library".split())
    p=sub.add_parser("axis")
    p.add_argument("directory",type=Path)
    p.add_argument("view",choices=["hero","on","side"])
    p.add_argument("points",type=Path)
    p=sub.add_parser("rough")
    p.add_argument("edl",type=Path)
    p.add_argument("media",type=Path)
    p.add_argument("output",type=Path)
    args=cli.parse_args()
    if args.cmd=="verify":
        return verify()
    verify_release()
    if args.cmd=="list":
        for group,entries in read(HERE/"catalog.json").items():
            for entry in entries:print(group,entry["name"],entry["project"],entry["scope"])
        return
    if args.cmd=="rough":
        from rough import assemble
        return assemble(args.edl,args.media,args.output)
    project=args.directory.resolve()
    if args.cmd=="new":
        need(ROOT in project.parents,"create the project in this checkout")
        return create(project,args.title)
    if args.cmd=="axis":
        from axis import measure
        import json
        gate(project,"stills")
        width=read(project/"profile.json")["width" if args.view=="hero" else "controlWidth"]
        pose=read(project/"review/poses.json")[args.view]
        print(json.dumps(measure(pose,width,read(args.points)),indent=2))
        return
    if args.cmd=="lock":
        return freeze(project)
    if args.cmd=="stills":
        from capture import capture
        return capture(project,args.keep_bake)
    if args.cmd=="check":
        return gate(project,args.stage)
    from accept import identity
    gate(project,"plan")
    cfg=read(project/"profile.json")
    need(cfg["workflow"]==VERSION,"wrong motion profile")
    lock=read(project/"lock.json")
    study=project/cfg["study"]
    sets=read(study/"review/render.json")["sets"]
    values={name:identity(args.export/name,ref) for name,ref in sets.items()}
    file=project/"review/geometry.json"
    need(not file.exists(),"archive the previous record first")
    file.parent.mkdir(exist_ok=True)
    save(file,dict(lock=sha(project/"lock.json"),
                   proof=lock["proof"],sets=values))


if __name__=="__main__":
    try:main()
    except (ValueError,KeyError,TypeError,OSError,subprocess.CalledProcessError) as error:
        sys.exit("HOLD "+str(error))
