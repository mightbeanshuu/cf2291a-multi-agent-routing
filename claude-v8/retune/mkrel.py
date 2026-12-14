# mkrel.py NAME "NOTE" [w16 edits as OLD=>NEW ...] [--clu OLD=>NEW ...] : release builder = build_sc.py packaging of
# speed/r4/w16.cpp (+ clu2/rel_d.h gate) with exact-string edits; writes releases/NAME/submission.cpp (+ .pre.cpp kept in retune/src).
import sys,os
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
sys.path.insert(0,R+'/claude-v8/speed/r4')
from minify import minify
from macro2 import compress
name,note=sys.argv[1],sys.argv[2];src=open(R+'/claude-v8/speed/r4/w16.cpp').read();fn=open(R+'/claude-v8/clu2/rel_d.h').read()
tgt='w'
for a in sys.argv[3:]:
    if a=='--clu':tgt='c';continue
    o,n=a.split('=>')
    if tgt=='w':assert src.count(o)==1,o;src=src.replace(o,n)
    else:assert fn.count(o)==1,o;fn=fn.replace(o,n)
first='// %s: v14SC (v14Lb + beam speedups + clu2 annealer) re-tuned at judge-equivalent compute: %s'%(name,note)
L=src.split('\n');src=src.replace(L[0],first,1)
ea='return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};'
assert src.count(ea)==1;src=src.replace(ea,'return (getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1.)*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};')
src=src.replace('int main(){',fn+'int main(){',1)
anchor='struct Eval{ll c=0;double g=0,e=0;};'
gate='''if(n>40&&!getenv("ROUTE_NOLS")){double a1=0,a2=0,a3=0,a4=0,a5=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){double x=S[a][b],y=S[b][a];a1+=x;a2+=y;a3+=x*x;a4+=y*y;a5+=x*y;}
double vx=a3/np-(a1/np)*(a1/np),vy=a4/np-(a2/np)*(a2/np);if(vx>1e-9&&vy>1e-9&&(a5/np-(a1/np)*(a2/np))/sqrt(vx*vy)>.3){
vector<int> hb=hbLS(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,elapsed,limit-.02,getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL,p);
if(!hb.empty()){string s;for(int k=0;k<n;k++){s+=to_string(hb[k]+1);s+=(k+1==n?'\\n':' ');}fputs(s.c_str(),stdout);return 0;}}}
'''
src=src.replace(anchor,gate+anchor,1)
outp=os.environ.get('OUT') or R+'/releases/'+name+'/submission.cpp';os.makedirs(os.path.dirname(outp),exist_ok=True)
open(outp+'.pre.cpp','w').write(src)
m=compress(minify(src));open(outp,'w').write(m);print(name,'size',len(m.encode()))
