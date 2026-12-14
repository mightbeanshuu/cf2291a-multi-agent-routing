#!/usr/bin/env python3
# packv14.py SRC NAME "comment": release copy of a v14-family single-file solver (drops LOCAL_CHECK blocks, the unused dual routine and debug hooks)
import re,sys,os
src,name,comment=sys.argv[1],sys.argv[2],sys.argv[3]
s=open(src).read()
s=s[s.index('\n')+1:]  # replace header comment
s=re.sub(r'#ifdef LOCAL_CHECK\n.*?#endif\n','',s,flags=re.S)
i=s.index('static void fbDuals(');j=s.index('static double fbAuction=0;');s=s[:i]+s[j:]
a=s.index('if(dualMode){fbDuals(');b=s.index('\n',s.index('for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;for(int b=0;b<n;b++)w[b]=(float)(w[b]-dAl[a]-dBe[b]);}}',a))
s=s[:a]+s[b+1:]
for pat in [r'if\(getenv\("FB_\w+"\)\)fb\w+=atoi\(getenv\("FB_\w+"\)\);',r'if\(getenv\("ROUTE_FBW"\)\)Wm=atoi\(getenv\("ROUTE_FBW"\)\);',r'&&!getenv\("ROUTE_FBW"\)',r'getenv\("ROUTE_FBD"\)\?atoi\(getenv\("ROUTE_FBD"\)\):']:
    s=re.sub(pat,'',s)
s=re.sub(r'(?m)^if\(getenv\("ROUTE_DEBUG"\)\)fprintf\(stderr,.*\);\n','',s)
s=re.sub(r'if\(getenv\("FB_TRACE"\)[^;]*;','',s)
out='// %s: %s\n'%(name,comment)+s
os.makedirs('releases/'+name,exist_ok=True);open('releases/%s/submission.cpp'%name,'w').write(out)
print('releases/%s/submission.cpp'%name,len(out));assert len(out)<=65535,'too long for Codeforces'
