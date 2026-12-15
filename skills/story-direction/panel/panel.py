"""Run with: python panel.py run01 [prepare|shortlist|check]."""
import csv,sys,json,random,hashlib
from pathlib import Path
from collections import Counter
roles=set('ordinary impatient critic writer director share'.split())
def require(ok,note):
    if not ok: raise ValueError(note)
def read(d,name):return json.loads((d/(name+'.json')).read_text())
def seal(d,files):
    return {n:hashlib.sha256((d/n).read_bytes()).hexdigest() for n in files}
def vote(keys,ballots,second=False):
    require(set(ballots)==roles,'六份意见缺失')
    total,counts,first,yes,hard=[Counter() for _ in range(5)]
    n=3 if second else 4
    for r in ballots.values():
        seq=r['rank']
        require(isinstance(seq,str) and n==len(seq)==len(set(seq)) and set(seq)<=keys,'排名错误')
        if second:
            for k in ['ok','fatal']:
                require(isinstance(r[k],str) and set(r[k])<=keys and len(set(r[k]))==len(r[k]),'票号错误')
            require(not set(r['ok'])&set(r['fatal']) and r['note'].strip(),'矛盾票')
            yes.update(r['ok']);hard.update(r['fatal'])
        else:
            require(set(r['risk'])==set(seq) and all(x.strip() for x in r['risk'].values()) and r['reject'].strip(),'缺反方意见')
        first[seq[0]]+=1
        for j,key in enumerate(seq):
            total[key]+=n-j-int(second);counts[key]+=1
    order=sorted(keys,key=lambda k:(-total[k],-counts[k],-first[k],k))
    return {k:total[k] for k in order},[k for k in order if not second or yes[k]>=4 and hard[k]<2]
def run(d,stage):
    rows=list(csv.reader((d/'pool.tsv').read_text().splitlines(),delimiter='\t'))
    require(len(rows)==30 and all(len(row)==5 and all(x.strip() for x in row) and row[3] in ('选','弃') for row in rows),'30 条五列')
    require(all(len(set(row[i] for row in rows))==30 for i in [1,2]),'重复标题或故事')
    selected=[r for r in rows if r[3]=='选']
    require(len(selected)==len(set(r[0] for r in selected))==10 and set(Counter(r[0] for r in rows).values())=={3},'十类各三取一')
    prior=read(d,'lock')['prior']
    require(len(prior)==len(set(prior))==3 and set(prior)<={r[1] for r in selected},'预判错误')
    random.Random(71).shuffle(selected)
    blind=dict(zip('ABCDEFGHJK',[r[2] for r in selected]))
    if stage=='prepare':
        with (d/'blind.json').open('x') as f:json.dump(blind,f,ensure_ascii=False,indent=2)
        return
    require(read(d,'blind')==blind,'初稿变化')
    first,keep=vote(set(blind),read(d,'first'))
    print('初轮',first)
    if stage=='shortlist':return
    m=read(d,'map')
    rev=read(d,'revised')
    require(set(m)==set(rev)==set('XYZ') and set(m.values())==set(keep[:3]),'改稿对象错误')
    require(len(set(rev.values()))==3 and all(v.strip() and v!=blind[m[k]] for k,v in rev.items()),'未修改')
    evidence=seal(d,['pool.tsv','lock.json','blind.json','first.json','map.json','revised.json','final.json'])
    if stage=='seal':
        with (d/'evidence.json').open('x') as f:json.dump(evidence,f,indent=2)
    else: require(stage=='check' and read(d,'evidence')==evidence,'封存材料已变更')
    final,passed=vote(set(m),read(d,'final'),True)
    print('复审',final)
    require(passed,'无合格稿，内部返修')
    print('试剪候选',passed[0],next(r[1] for r in selected if r[2]==blind[m[passed[0]]]))
if __name__=='__main__':run(Path(sys.argv[1]),sys.argv[2] if len(sys.argv)>2 else 'check')
