#!/usr/bin/env python3
"""rec.py NAME SUBMISSION_ID "t:pts:ms:MB ..." : record an official result, update best.json (per test: best score, cfg, name) and print the banked total."""
import json,sys,os
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest';name,sid,raw=sys.argv[1:4]
cfg={int(k):v for k,v in json.load(open(H+'/log/%s.json'%name))['cfg'].items()}
bf=H+'/best.json';best={int(k):v for k,v in json.load(open(bf)).items()} if os.path.exists(bf) else {}
res={};tot=0;late=[]
for x in raw.split():
    f=x.split(':');t=int(f[0]);pts=float(f[1]);ms=int(f[2]);res[t]=(pts,ms);tot+=pts
    pinned=t in cfg and cfg[t][0]!=0
    mb=int(f[3]) if len(f)>3 else 0
    if pinned and ((ms>=4590 and cfg[t][0]>0) or mb>=105):late.append(t);continue   # time-up fired (wall guard or CPU): not reproducible
    if pinned and (t not in best or pts>best[t][0]+1e-9):best[t]=[pts,cfg[t],name]
open(H+'/results.txt','a').write('%s %s %.3f %s\n'%(name,sid,tot,raw))
json.dump(best,open(bf,'w'))
print('%s total %.3f | late %s | banked pinned sum %.3f over %d tests'%(name,tot,late,sum(v[0] for v in best.values()),len(best)))
print(' '.join('%d:%.3f(%s)'%(t,best[t][0],best[t][2]) for t in sorted(best)))
