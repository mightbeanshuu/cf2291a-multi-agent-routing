# mkrel.py IN.h OUT.h K=V ... : hardcode ev("K",d) -> value (V or default), drop ev() def and LS_V debug
import sys,re
src=open(sys.argv[1]).read();kv=dict(a.split('=') for a in sys.argv[3:])
src=re.sub(r'^//.*\n','',src,flags=re.M)
src=src.replace('static double ev(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}\n','')
def rep(m):
    k,d=m.group(1),m.group(2);return kv.get(k,d)
src=re.sub(r'ev\("(\w+)",([^)]*)\)',rep,src)
src=src.replace('if(getenv("LS_V"))fprintf(stderr,"it %lld bo %.5f\\n",it,bo);','')
assert 'ev(' not in src and 'LS_' not in src, [l for l in src.split('\n') if 'LS_' in l or 'ev(' in l]
open(sys.argv[2],'w').write(src)
