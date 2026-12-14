#!/usr/bin/env python3
# compact/harness.py IN OUT : ../speed/harness.py + prints "FS <score>" (objective of every beam output) under FIXW
import sys,subprocess,os
d=os.path.dirname(os.path.abspath(__file__))
subprocess.check_call([sys.executable,d+'/../speed/harness.py',sys.argv[1],sys.argv[2]])
s=open(sys.argv[2]).read()
a='Eval z=eval(cp);if(z.c>B)return -1.;lastC=z.c;'
assert s.count(a)==1
s=s.replace(a,a+'\n#ifdef FIXW\nfprintf(stderr,"FS %.6f\\n",score(z));\n#endif\n')
open(sys.argv[2],'w').write(s)
