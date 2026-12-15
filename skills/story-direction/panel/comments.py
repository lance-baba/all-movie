"""Aggregate public lines in memory. No comment text is saved."""
import sys,re,hashlib,json
rules={'confusion':r"\b(?:don.?t (?:get|understand)|confused|explain|what happened)\b",
'anticipation':r'\b(?:wait for (?:it|the end)|part (?:2|two)|next part|ending)\b',
'social':r'\b(?:my (?:dad|mom|brother|sister|friend|boss)|send this|reminds me of)\b',
'laughter':r'😂|🤣|\b(?:lol|lmao|haha+)\b'}
h=hashlib.sha256()
rows=[]
for line in sys.stdin.buffer:
    h.update(line)
    s=line.decode('utf-8','replace').strip()
    if s: rows.append(s)
    if len(rows)==5000:break
if len(rows)<5000 or rows[0].startswith(('<','version https')):raise SystemExit('invalid sample')
print(json.dumps(dict(rows=len(rows),unique=len(set(rows)),digest=h.hexdigest(),counts={k:sum(bool(re.search(p,s,re.I)) for s in rows) for k,p in rules.items()}),indent=2))
