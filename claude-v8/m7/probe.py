#!/usr/bin/env python3
"""probe.py IN_unshort.cpp OUT.cpp W : judge speed probe. The MAIN beam round runs at pinned width W (no width control, no time-up);
its order is printed and the program exits. Calibration/pilot beams run as usual."""
import re,sys
s=open(sys.argv[1]).read();W=sys.argv[3]
def sub1(pat,fn):
    global s
    ms=list(re.finditer(pat,s));assert len(ms)==1,(pat,len(ms));m=ms[0];s=s[:m.start()]+fn(m.group(0))+s[m.end():]
sub1(r'static double gStar=-1,gLast=-1,gK=\.76;',lambda x:x+'static int prM=0;')
sub1(r'int We=\(fbSoft>0&&fbW0>0\)\?min\(W,fbW0\):W;',lambda x:x+'if(prM)We=W;')
sub1(r'const bool ctl=[^;]*;',lambda x:x[:-1]+'&&!prM;')
sub1(r'if\(timeUp\(\)\)\{',lambda x:'if(!prM&&timeUp()){')
sub1(r'fastBeam\(FI,Wm,',lambda x:'fastBeam(FI,(prM=1,%s),'%W)
sub1(r'Eval z=eval\(cp\);if\(z\.c>B\)return-1\.;',lambda x:x+"if(prM){for(int k=0;k<n;k++)cout<<cp[k]+1<<(k+1==n?'\\n':' ');cout.flush();exit(0);}")
open(sys.argv[2],'w').write(s)
