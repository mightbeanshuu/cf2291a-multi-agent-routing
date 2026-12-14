# build.py NAME OUT [SYMTH]: v14a1 + clustered gate -> hbLS
import sys;sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ls/build')
from minify import minify
from macro import compress
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
name,outp=sys.argv[1],sys.argv[2];th=sys.argv[3] if len(sys.argv)>3 else '.3'
src=open(R+'/releases/v14a1/submission.cpp').read()
import os
fn=open(R+'/claude-v8/clu2/'+os.environ['FN']).read()
first='// %s: v14a1 + clustered-family gate (corr(S_ab,S_ba) > %s): beam skipped, heat-bath segment-insertion annealer for the whole time'%(name,th)+os.environ.get('NOTE','')
L=src.split('\n');src=src.replace(L[0],first,1)
assert src.count('int main(){')==1
src=src.replace('int main(){',fn+'int main(){',1)
anchor='struct Eval{ll c=0;double g=0,e=0;};'
assert src.count(anchor)==1
gate='''if(n>40&&!getenv("ROUTE_NOLS")){double a1=0,a2=0,a3=0,a4=0,a5=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){double x=S[a][b],y=S[b][a];a1+=x;a2+=y;a3+=x*x;a4+=y*y;a5+=x*y;}
double vx=a3/np-(a1/np)*(a1/np),vy=a4/np-(a2/np)*(a2/np);if(vx>1e-9&&vy>1e-9&&(a5/np-(a1/np)*(a2/np))/sqrt(vx*vy)>%s){
vector<int> hb=hbLS(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,elapsed,limit-.02,getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL,p);
if(!hb.empty()){string s;for(int k=0;k<n;k++){s+=to_string(hb[k]+1);s+=(k+1==n?'\\n':' ');}fputs(s.c_str(),stdout);return 0;}}}
'''%th
src=src.replace(anchor,gate+anchor,1)
m=compress(minify(src))
open(outp,'w').write(m);print('size',len(m.encode()))
