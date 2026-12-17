"""V9.5.1 per-film action log, immutable packages and separate admission records."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
MOVIE = HERE.parent/'v95/movie.py'


def need(condition, message):
    if not condition:
        raise ValueError(message)


def slug(value):
    need(isinstance(value, str) and re.fullmatch('[a-z][a-z0-9-]{0,79}', value), 'invalid id')
    return value


def read(path):
    return json.loads(path.read_text(encoding='utf-8'))


def digest(data):
    return hashlib.sha256(json.dumps(data, sort_keys=True, allow_nan=False).encode()).hexdigest()


def sha(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('x', encoding='utf-8') as f:
        json.dump(data, f, indent=2, ensure_ascii=False, allow_nan=False)
        f.write('\n')


def file(root, name):
    path = root/name
    need(not Path(name).is_absolute() and root.resolve() in path.resolve().parents
         and not path.is_symlink() and path.is_file() and path.stat().st_size, 'missing or unsafe '+name)
    return path


def words(record, keys):
    for k in keys.split():
        need(isinstance(record[k], str) and record[k].strip(), 'missing '+k)


def timeline(film, filename):
    path = file(film, filename)
    data = read(path)
    shots = data.get('cuts') or data.get('shots')
    need(isinstance(shots, list) and shots, 'need cuts or shots')
    return sha(path), shots


def begin(film, filename):
    version, shots = timeline(film, filename)
    write(film/'actions.json', dict(version='9.5.1', timeline=filename, sha256=version,
        shots=[dict(shot=i, actions=[], reason='') for i in range(len(shots))]))


def bundled():
    return {row['id'] for row in read(HERE/'report.json')['checks']}


def inspect_take(folder):
    data = read(file(folder, 'take.json'))
    words(data, 'title contacts curve run note')
    need(isinstance(data['params'], dict) and data['params'], 'missing rig parameters')
    need(isinstance(data['sources'], list) and data['sources'], 'missing runnable files')
    preview = file(folder, data['preview'])
    if preview.suffix.lower()=='.mp4':
        fingerprint(preview)
    else:
        need(preview.suffix.lower()=='.html' and '<script' in preview.read_text().lower(),
             'need MP4 or runnable HTML preview')
    names = ['take.json', data['preview'], *data['sources']]
    need(len(set(names)) == len(names), 'duplicate file')
    for name in names:
        need(Path(name).name == name and name != 'origin.json', 'use flat, local files')
    return {name:sha(file(folder, name)) for name in names}


def identity(key):
    slug(key)
    if key in bundled():
        subprocess.run(['node', HERE/'verify.mjs'], check=True, stdout=subprocess.DEVNULL)
        return digest([key, sha(HERE/'report.json')])
    folder = HERE/'candidates'/key
    record = read(file(folder, 'origin.json'))
    need(record['id']==key and record['files']==inspect_take(folder), 'candidate changed '+key)
    return digest(record)


def collect(film, save=False):
    log = read(film/'actions.json')
    version, shots = timeline(film, log['timeline'])
    need(log['version']=='9.5.1' and version==log['sha256'], 'reconcile changed cut list')
    need([row['shot'] for row in log['shots']]==list(range(len(shots))), 'incomplete shot coverage')
    pending = {}
    for row in log['shots']:
        actions = row['actions']
        need(isinstance(actions, list), 'actions must be a list')
        if not actions:
            words(row, 'reason')
        for action in actions:
            words(action, 'id status note')
            key = slug(action['id'])
            state = action['status']
            if state=='failed':
                continue
            if state=='reused':
                approved(key)
                continue
            need(state=='passed' and key not in bundled(), 'use a unique take id')
            src = film/'action-takes'/key
            need(film.resolve() in src.resolve().parents, 'unsafe take folder')
            entry = pending.setdefault(key, dict(id=key, film=film.name, timeline=version,
                                               shots=[], files=inspect_take(src)))
            entry['shots'].append(dict(index=row['shot'], note=action['note']))
    for key, info in pending.items():
        dest = HERE/'candidates'/key
        if save and not dest.exists():
            dest.parent.mkdir(exist_ok=True)
            with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
                stage = Path(tmp)/key
                write(stage/'origin.json', info)
                for name in info['files']:
                    shutil.copyfile(film/'action-takes'/key/name, stage/name)
                stage.rename(dest)
        need(identity(key)==digest(info), 'archive mismatch, create a new revision '+key)
    return dict(log=sha(film/'actions.json'), candidates={k:digest(v) for k,v in pending.items()})


def wrap(film):
    result = collect(film, True)
    target = film/'actions.lock.json'
    if not target.exists():
        write(target, result)
    check(film)


def check(film):
    need(collect(film)==read(film/'actions.lock.json'), 'stale wrap record')


def prepare(key):
    hash_id = identity(key)
    folder = HERE/'evidence'/key
    cases = [dict(role=role, prop='', geometry='', scene='', mesh='', preview='',
                  params={}, contact='', speed=None, reviewer='', feedback='', passed=False)
             for role in ('original','swap-a','swap-b')]
    write(folder/'cases.json', dict(id=key, component=hash_id, cases=cases))


def fingerprint(path):
    # Decode all frames. Changing the container or file metadata is not a new take.
    command = ['ffmpeg','-nostdin','-v','error','-xerror','-protocol_whitelist','file',
               '-f','mov','-i',path,'-map','0:v:0','-an','-vf','scale=160:90,format=gray',
               '-f','rawvideo','-']
    h = hashlib.sha256()
    count = 0
    first = None
    moving = False
    with subprocess.Popen(command, stdout=subprocess.PIPE) as job:
        while frame := job.stdout.read(160*90):
            if first is None:
                first = frame
            moving |= frame != first
            h.update(frame)
            count += 1
        need(job.wait()==0 and count>=2 and moving, 'missing or static MP4')
    return h.hexdigest()


def shape(path):
    # Compare local vertices in canonical axes, ignoring ordering, units and position.
    vertices = read(path)
    need(isinstance(vertices, list) and len(vertices)>=4, 'export prop vertices as JSON')
    for point in vertices:
        need(isinstance(point,list) and len(point)==3 and all(
            type(x) in (int,float) and math.isfinite(x) for x in point), 'invalid prop vertex')
    low = list(map(min,zip(*vertices)))
    size = max(max(row[i]-low[i] for i in range(3)) for row in vertices)
    need(size>0,'empty prop')
    points = {tuple(round((x-low[i])/size*100000) for i,x in enumerate(row)) for row in vertices}
    need(len(points)>=4,'degenerate prop')
    return digest(sorted(points))


def review(key):
    current = identity(key)
    folder = HERE/'evidence'/key
    record = read(file(folder, 'cases.json'))
    need(record['id']==key and record['component']==current, 'wrong component revision')
    cases = record['cases']
    need([c['role'] for c in cases]==['original','swap-a','swap-b'], 'need original + two swaps')
    evidence = []
    scenes = {}
    for c in cases:
        words(c, 'prop geometry scene mesh preview reviewer feedback contact')
        need(c['passed'] is True and type(c['speed']) in (int,float) and c['speed']==1,
             'need passed 1x review for '+c['role'])
        need(isinstance(c['params'], dict) and c['params'], 'missing parameters')
        # Prop-only geometry and bare set must be separate exports without camera/material.
        geometry, mesh, preview = [file(folder,c[k]) for k in ('geometry','mesh','preview')]
        item = dict(shape=shape(geometry), geometry=sha(geometry), mesh=sha(mesh), video=sha(preview), pixels=fingerprint(preview))
        need(item['geometry']!=item['mesh'], 'separate prop and set')
        scene = c['scene'].strip().casefold()
        need(scenes.setdefault(scene,item['mesh'])==item['mesh'], 'inconsistent bare set')
        evidence.append(item)
    need(len({c['prop'].strip().casefold() for c in cases})==3, 'repeated prop')
    need(len({item['shape'] for item in evidence})==3, 'repeated prop geometry')
    need(len({item['pixels'] for item in evidence})==3, 'repeated footage')
    need(len(set(scenes.values()))>=2, 'need two different sets')
    return digest([record, evidence])


def decision(key):
    proof = review(key)
    approval = read(file(HERE/'evidence'/key,'approval.json'))
    words(approval,'reviewer feedback')
    need(approval['digest']==proof and approval['approved'] is True, 'missing or stale sign-off')
    return dict(id=key, component=identity(key), approval=approval)


def approved(key):
    expect = decision(key)
    need(read(HERE/'approved'/(key+'.json'))==expect, 'stale admission '+key)


def admit(key):
    record = decision(key)
    write(HERE/'approved'/(key+'.json'), record)


def catalog():
    keys = bundled() | {p.parent.name for p in (HERE/'candidates').glob('*/origin.json')}
    for path in sorted((HERE/'approved').glob('*.json')):
        need(path.stem in keys, 'orphan approval')
        approved(path.stem)
        print('APPROVED',path.stem)
        keys.remove(path.stem)
    for key in sorted(keys):
        print('CANDIDATE',key,identity(key)[:12])


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    sub = cli.add_subparsers(dest='cmd',required=True)
    sub.add_parser('list')
    new = sub.add_parser('new')
    new.add_argument('study',type=Path)
    new.add_argument('title')
    for name in ('begin','wrap','check','release','library'):
        cmd = sub.add_parser(name)
        cmd.add_argument('film',type=Path)
        if name=='begin':
            cmd.add_argument('timeline',nargs='?',default='profile.json')
    for name in ('prepare','review','admit'):
        sub.add_parser(name).add_argument('id',type=slug)
    args = cli.parse_args()
    if args.cmd=='list':
        return catalog()
    if args.cmd=='new':
        subprocess.run([sys.executable,MOVIE,'new',args.study,args.title],check=True)
        with (args.study/'WORKSHEET.md').open('a',encoding='utf-8') as f:
            f.write('\n'+(HERE/'WORKSHEET.md').read_text())
        return
    if args.cmd=='begin':
        begin(args.film,args.timeline)
    elif args.cmd=='wrap':
        wrap(args.film)
    elif args.cmd in ('check','release','library'):
        check(args.film)
        if args.cmd!='check':
            sys.path.insert(0,str(HERE.parent/'v10rc'))
            from dispatch import route
            adapter=route(args.film)
            need(adapter!='web-release','use deliver.py for web releases')
            if adapter=='audit-release':
                import release_gate
                cfg=read(args.film/'profile.json')
                cfg['height']=cfg['width']//2
                manifest=read(args.film/'acceptance/release.json')
                master=file(args.film,manifest['name'])
                release_gate.verify(args.film,master,adapter,cfg)
                subprocess.run([sys.executable,HERE.parent/"v10rc/studio.py","audit-release",args.film],check=True)
            subprocess.run([sys.executable,MOVIE,'check',args.film,args.cmd],check=True)
    elif args.cmd=='prepare':
        prepare(args.id)
    elif args.cmd=='review':
        print('Evidence digest', review(args.id))
        return
    else:
        admit(args.id)
    print('PASS',args.cmd)


if __name__=='__main__':
    try:
        main()
    except (OSError, ValueError, KeyError, TypeError, subprocess.CalledProcessError) as error:
        sys.exit('HOLD '+str(error))
