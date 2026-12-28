from pathlib import Path
import zipfile,hashlib
with zipfile.ZipFile('hand-in-hand-720.zip','w',zipfile.ZIP_STORED) as z:
 z.write('film.mp4','hand-in-hand-720.mp4')
 z.write('cover.jpg');z.write('post.txt')
with zipfile.ZipFile('hand-in-hand-720.zip') as z:
 assert z.testzip() is None
 assert z.read('hand-in-hand-720.mp4')==Path('film.mp4').read_bytes()
 assert z.read('post.txt').decode().strip() in Path('PUBLISH.md').read_text()
