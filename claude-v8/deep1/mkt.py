#!/usr/bin/env python3
# mkt.py BASE_unshort.cpp OUT.cpp TABLE_LOG.json "comment" : harvest table build (gen.py -> m7/short.py -> short2.py) of BASE with a logged table, into OUT (no writes elsewhere)
import json,sys,subprocess,os
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';H=R+'/claude-v8/harvest';D=R+'/claude-v8/deep1/tmp';os.makedirs(D,exist_ok=True)
keys={int(k):v for k,v in json.load(open(H+'/keys.json')).items()}
cfg={int(k):v for k,v in json.load(open(sys.argv[3]))['cfg'].items()}
def row(t):
    c=cfg[t];r=[keys[t]]+c[:4]+[0];x=c[4:];assert len(x)%2==0 and len(x)<=10
    for i in range(0,len(x),2):
        if x[i]==0:r[5]=x[i+1]
        elif x[i]<10:r+=[0,x[i],x[i+1]]
        elif x[i]>=1000:r+=[-(x[i]%1000),100000+x[i]//1000,x[i+1]]
        else:r+=[-x[i],99999,x[i+1]]
    return r
T=[row(t) for t in sorted(cfg) if cfg[t][0]!=0]
json.dump(T,open(D+'/tab.json','w'))
subprocess.check_call(['python3',H+'/gen.py',sys.argv[1],D+'/u.cpp',D+'/tab.json'])
subprocess.check_call(['python3',R+'/claude-v8/m7/short.py',D+'/u.cpp',D+'/s.cpp',sys.argv[4]],stdout=subprocess.DEVNULL)
subprocess.check_call(['python3',H+'/short2.py',D+'/s.cpp',sys.argv[2]],stdout=subprocess.DEVNULL)
print(sys.argv[2],len(open(sys.argv[2],'rb').read()),'B')
