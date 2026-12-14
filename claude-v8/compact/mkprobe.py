#!/usr/bin/env python3
# mkprobe.py SRC.cpp NAME "desc" : fixed-width judge probe like releases/probeW2000s (harness, FB hash print dropped, minified, FIXW 2000 on line 2)
import sys,os,subprocess,re
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';sys.path.insert(0,R+'/claude-v8/speed/r4')
from minify import minify
from macro2 import compress
src,name,desc=sys.argv[1],sys.argv[2],sys.argv[3];W=os.environ.get('PW','2000')
tmp='/private/tmp/claude-501/s/186097679983/scratchpad/'+name+'.h.cpp'
subprocess.check_call([sys.executable,R+'/claude-v8/speed/harness.py',src,tmp])
s=open(tmp).read();os.remove(tmp)
i=s.index('#ifdef FIXW\n{uint64_t h=1469598103934665603ULL;');j=s.index('#endif\n',i)+7;s=s[:i]+s[j:]
m=compress(minify(s));L=m.split('\n',1)
m='// %s: %s\n#define FIXW %s\n'%(name,desc,W)+L[1]
os.makedirs(R+'/releases/'+name,exist_ok=True);open(R+'/releases/'+name+'/submission.cpp','w').write(m)
print(name,'size',len(m.encode()))
