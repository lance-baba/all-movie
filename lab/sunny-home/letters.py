import os
with open(os.environ['D']+'/letters','ab') as f:f.truncate(64*256*1024)
