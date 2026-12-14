"""Prepare a local A/B page from verified outputs only. No network access."""
from bake import P, sha, read, check, sys, shutil, src
rep,standard,changed,dst=map(P,sys.argv[1:])
r=read(rep)
check(r['standard']['decodedRGB']==r['reference']['decodedRGB'],'video changed')
check(r['standard']['rawMatches']==72 and all(v['channelsDifferent']==0 for v in r['independentChecks']),'failed checks')
before=r['reference']['timeEstimate']
cold=r['integrated']['seconds']
warm=r['standard']['throughMux']
page=(src/'index.html').read_text()
for key,value in {'BASE':round(before),'COLD':round(cold,1),'WARM':round(warm,2),
                  **{'P'+str(i):round(t/max(before,cold)*100,3) for i,t in enumerate((before,cold,warm))}}.items():
    page=page.replace('@'+key+'@',str(value))
dst.mkdir(exist_ok=False)
for origin,key,target in ((standard,'standard','rerender.mp4'),(changed,'doubleRain','rain.mp4')):
    movie=origin/'haiyan.mp4'
    check(sha(movie)==r[key]['output'],'invalid '+key)
    shutil.copyfile(movie,dst/target)
(dst/'index.html').write_text(page)
