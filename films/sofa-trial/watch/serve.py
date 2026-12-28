"""Private review on the environment's authenticated preview portal."""
from pathlib import Path
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
from urllib.parse import urlsplit
import re,os
directory=Path(__file__).resolve().parent
base=directory.parent
movie=base/'sofa-60.mp4'
items={
    '/':(directory/'index.html','text/html; charset=utf-8'),
    '/sofa-60':(directory/'index.html','text/html; charset=utf-8'),
    '/sofa-60/':(directory/'index.html','text/html; charset=utf-8'),
    '/sofa-60/cover.jpg':(directory/'cover.jpg','image/jpeg'),
    '/sofa-60/sofa-60.mp4':(movie,'video/mp4'),
    '/sofa-60/download.mp4':(movie,'video/mp4'),
    '/sofa-60/sofa-60.zip':(directory/'sofa-60.zip','application/zip'),
    '/sofa-60/credits.txt':(base/'CREDITS.md','text/plain; charset=utf-8')
}
def portion(value,total):
    m=re.fullmatch(r'bytes=(\d{0,16})-(\d{0,16})',value)
    if not m or not any(m.groups()): raise ValueError
    begin,end=m.groups()
    if not begin:
        if int(end)==0:raise ValueError
        return max(total-int(end),0),total-1
    a=int(begin)
    z=min(int(end),total-1) if end else total-1
    if a>z:raise ValueError
    return a,z
class Review(BaseHTTPRequestHandler):
    protocol_version='HTTP/1.1'
    def do_HEAD(self): self.reply(False)
    def do_GET(self): self.reply(True)
    def reply(self,body):
        uri=urlsplit(self.path).path
        if uri not in items: return self.send_error(404)
        path,kind=items[uri]
        if not path.is_file():return self.send_error(404)
        length=path.stat().st_size
        rng=self.headers.get('Range')
        a,z=0,length-1
        if rng:
            try:a,z=portion(rng,length)
            except ValueError:
                self.send_response(416)
                self.send_header('Content-Range',f'bytes */{length}')
                self.send_header('Content-Length','0')
                self.end_headers()
                return
        self.send_response(206 if rng else 200)
        if rng:self.send_header('Content-Range',f'bytes {a}-{z}/{length}')
        self.send_header('Accept-Ranges','bytes')
        self.send_header('Content-Type',kind)
        self.send_header('X-Content-Type-Options','nosniff')
        self.send_header('Cache-Control','private, no-cache')
        self.send_header('Referrer-Policy','no-referrer')
        self.send_header('Content-Length',str(z-a+1))
        if uri.endswith('.zip'): self.send_header('Content-Disposition','attachment; filename="sofa-60.zip"')
        if uri.endswith('/download.mp4'): self.send_header('Content-Disposition','attachment; filename="sofa-60.mp4"')
        self.end_headers()
        if not body:return
        with path.open('rb') as f:
            f.seek(a)
            try:
                while a<=z:
                    data=f.read(min(z-a+1,256*1024))
                    if not data:break
                    self.wfile.write(data)
                    a+=len(data)
            except (BrokenPipeError, ConnectionResetError):pass
    def log_message(self, *args):pass
if __name__=='__main__':
    ThreadingHTTPServer(('0.0.0.0',int(os.environ.get('PORT',3000))),Review).serve_forever()
