"""Run in a Git worktree after push. Exits nonzero on divergence or pending changes."""
import subprocess as sp
def git(*args):
    return sp.check_output(['git',*args],text=True).strip()
branch=git('symbolic-ref','--short','HEAD')
sha=git('rev-parse','HEAD')
remote=git('ls-remote','--exit-code','origin','refs/heads/'+branch).split()[0]
print(branch,sha,remote)
pending=git('status','--porcelain','--untracked-files=all')
if pending:
    print(pending)
if pending or remote!=sha:
    raise SystemExit('Review pending files or remote mismatch')
print('Verified branch tip')
