"""Download the five original processed files to a new or existing scratch directory."""
import argparse
import hashlib
import shutil
import urllib.request
from pathlib import Path
from extract import STREAMS

def verify(path,expected):
    with path.open('rb') as f:
        return hashlib.file_digest(f,'md5').hexdigest() == expected

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('directory',type=Path)
    root=parser.parse_args().directory
    root.mkdir(parents=True,exist_ok=True)
    for i,(fid,md5) in enumerate(STREAMS,1):
        dst=root/f'p{i}.csv'
        if dst.exists():
            if verify(dst,md5):continue
            raise ValueError(f'Unexpected contents at {dst}')
        tmp=dst.with_suffix('.partial')
        with urllib.request.urlopen(f'https://ndownloader.figshare.com/files/{fid}',timeout=120) as f:
            with tmp.open('wb') as g:shutil.copyfileobj(f,g)
        if not verify(tmp,md5):raise ValueError(f'Incomplete download at {tmp}')
        tmp.replace(dst)
