from build import root, build,manifest
from zipfile import ZipFile, ZIP_DEFLATED
preview=build()
target=root/'public/studio'
target.mkdir(parents=True,exist_ok=True)
(target/'index.html').write_bytes(preview.read_bytes())
with ZipFile(target/'studio.zip','w',ZIP_DEFLATED) as out:
 for file in sorted(set(manifest())|{'version.json','README.md','verify.py','new.py','package.py'}|{p.relative_to(root).as_posix() for p in root.glob('shows/*.json')}):
  out.write(root/file,file)
 out.write(preview,'index.html')
