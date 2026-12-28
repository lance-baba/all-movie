import sys, subprocess
frames=sys.argv[1:] or list(map(str,range(480)))
subprocess.run(['bash','run.sh',*frames],check=True)
