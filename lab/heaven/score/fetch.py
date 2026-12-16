"""Fetch only the selected CC0 VSCO 2 CE takes at the pinned revision."""
import concurrent.futures, hashlib, json, subprocess, sys, urllib.parse
from pathlib import Path
spec=json.loads(Path(__file__).with_name("bank.json").read_text())
def digest(data):
    return hashlib.sha1(f"blob {len(data)}\0".encode()+data).hexdigest()
def fetch(row):
    _,_,name,sha,size=row
    target=cache/(sha+".wav")
    if target.exists() and digest(target.read_bytes())==sha:return
    url="https://raw.githubusercontent.com/sgossner/VSCO-2-CE/"+spec["commit"]+"/"+urllib.parse.quote(name)
    buf=subprocess.check_output(["curl","--retry","2","--max-time","50","-fsSL",url])
    if len(buf)!=size or digest(buf)!=sha:raise ValueError("sample mismatch "+name)
    target.write_bytes(buf)
if __name__=="__main__":
    cache=Path(sys.argv[1])
    cache.mkdir(parents=True,exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as pool:
        list(pool.map(fetch,spec['files']))
    print(len(spec['files']),'verified')
