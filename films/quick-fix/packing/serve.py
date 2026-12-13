from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
from pathlib import Path
import re
class Player(SimpleHTTPRequestHandler):
 def do_GET(self):
  name={'/':'index.html','/index.html':'index.html','/cover.jpg':'cover.jpg','/packing.mp4':'packing.mp4'}.get(self.path)
  if not name:return self.send_error(404)
  data=Path(name).read_bytes()
  match=re.fullmatch('bytes=([0-9]+)-([0-9]*)',self.headers.get('Range',''))
  self.send_response(206 if match else 200)
  self.send_header('Accept-Ranges','bytes')
  self.send_header('Content-Type',self.guess_type(name))
  if match:
   first=int(match[1]);last=min(int(match[2] or len(data)-1),len(data)-1)
   self.send_header('Content-Range',f'bytes {first}-{last}/{len(data)}')
   data=data[first:last+1]
  self.send_header('Content-Length',str(len(data)))
  self.end_headers()
  try:self.wfile.write(data)
  except (ConnectionResetError,BrokenPipeError):pass
def server():return ThreadingHTTPServer(('127.0.0.1',39211),Player)
if __name__=='__main__':server().serve_forever()
