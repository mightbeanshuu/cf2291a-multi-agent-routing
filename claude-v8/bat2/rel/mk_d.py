# v14b2d: v14s4 + clustered/path family (pathFam): beam replaced by regret-priority Sidney chain contraction (exact composite-ratio cost delta, window-aware merges) + EDF repair, then v14s4 annealer/finish
import sys
s=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read()
rep=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2/rel/rep.inc').read()
a='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
assert s.count(a)==1
blk=r'''bool sdOk=false;if(pathFam&&n>22&&!getenv("ROUTE_NOSD")){
'''+rep+r'''const double al=1/(Q+.9*100*(n-1));auto w=[&](int a,int b){return al*S[a][b]-.002*R[a][b];};
vector<int> cid(n),fi(n),la(n);vector<long double> CO(n),CP(n);vector<vector<int>> mem(n);vector<char> alv(n,1);
for(int i=0;i<n;i++){cid[i]=fi[i]=la[i]=i;CO[i]=o[i];CP[i]=pin[i];mem[i]={i};}
auto cmpc=[&](int a,int b){long double x=CO[a]*CP[b],y=CO[b]*CP[a];return x!=y?x<y:a<b;};
while(1){vector<int> od;for(int c=0;c<n;c++)if(alv[c])od.push_back(c);sort(od.begin(),od.end(),cmpc);int M=od.size();vector<int> ix(n),pS(M+1,0);vector<long double> pO(M+1,0),pP(M+1,0);
for(int i=0;i<M;i++){ix[od[i]]=i;pO[i+1]=pO[i]+CO[od[i]];pP[i+1]=pP[i]+CP[od[i]];pS[i+1]=pS[i]+mem[od[i]].size();}
auto spl=[&](int lo,int hi,long double OC,long double PC){while(lo<hi){int md=(lo+hi)/2,z=od[md];if(CO[z]*PC<OC*CP[z])lo=md+1;else hi=md;}return lo;};
auto vio=[&](const vector<int>&mm,int p0){int v=0;for(int i=0;i<(int)mm.size();i++){int p=p0+i,u=mm[i];v+=max(0,l[u]-p)+max(0,p-r[u]);}return v;};
int bX=-1,bY=-1;double bP=-1e300;
for(int X:od){int a=la[X],cnt=0,y1=-1;double v1=-1e300,v2=-1e300;
for(int b:neighbors[a]){if(b==a)continue;if(++cnt>10)break;int Y=cid[b];if(Y==X||fi[Y]!=b)continue;
bool bad=0;for(int u:mem[X])for(int q:in[u])if(cid[q]==Y)bad=1;if(bad)continue;
long double OX=CO[X],PX=CP[X],OY=CO[Y],PY=CP[Y],OC=OX+OY,PC=PX+PY;int ia=ix[X],ib=ix[Y],lo=min(ia,ib)+1,hi=max(ia,ib),L2=spl(lo,hi,OC,PC);
long double so1=pO[L2]-pO[lo],sp1=pP[L2]-pP[lo],so2=pO[hi]-pO[L2],sp2=pP[hi]-pP[L2];
long double dc=ia<ib?(so1*PX-OX*sp1)+(OY*sp2-so2*PY):(OX*PY-OY*PX)+(so1*PY-OY*sp1)+(OX*sp2-so2*PX);
int Lc=spl(0,M,OC,PC),p0=pS[Lc];if(ia<Lc)p0-=mem[X].size();if(ib<Lc)p0-=mem[Y].size();vector<int> mm=mem[X];mm.insert(mm.end(),mem[Y].begin(),mem[Y].end());
if(vio(mm,p0)>vio(mem[X],pS[ia])+vio(mem[Y],pS[ib]))continue;
double v=w(a,b)-(double)(dc/B);if(v>v1){v2=v1;v1=v;y1=Y;}else if(v>v2)v2=v;}
if(y1>=0&&v1>0&&v1-max(0.,v2)>bP){bP=v1-max(0.,v2);bX=X;bY=y1;}}
if(bX<0)break;for(int u:mem[bY]){mem[bX].push_back(u);cid[u]=bX;}mem[bY].clear();alv[bY]=0;la[bX]=la[bY];CO[bX]+=CO[bY];CP[bX]+=CP[bY];}
vector<int> od,pr;for(int c=0;c<n;c++)if(alv[c])od.push_back(c);sort(od.begin(),od.end(),cmpc);for(int c:od)for(int u:mem[c])pr.push_back(u);
sdOk=setStart(rep(pr));if(getenv("ROUTE_SDDIAG"))cerr<<"{\"sd\":"<<sdOk<<",\"sc\":"<<(sdOk?score(bestE):0.)<<",\"t\":"<<elapsed()<<"}\n";}
'''
s=s.replace(a,blk+'if(!sdOk&&n>22&&!corrFam&&!(getenv("ROUTE_FB")',1)
open(sys.argv[1],'w').write(s)
