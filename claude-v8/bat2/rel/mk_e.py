# v14b2e: v14s4 + clique-cluster gate (top-6 S graph splits into >=4 components covering >=80%): beam replaced by cluster construction
# (per cluster Smith-sorted contiguous ratio runs by DP: boundary penalty vs displacement regret; run order by exact subset DP <=12) + EDF repair, then v14s4 annealer/finish
import sys
s=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read()
rep=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2/rel/rep.inc').read()
a='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
assert s.count(a)==1
blk=r'''bool clOk=false;if(n>40&&!getenv("ROUTE_NOCL")){vector<int> par(n);iota(par.begin(),par.end(),0);function<int(int)> fd=[&](int x){return par[x]==x?x:par[x]=fd(par[x]);};
for(int a=0;a<n;a++){vector<int> c;for(int b=0;b<n;b++)if(b!=a)c.push_back(b);partial_sort(c.begin(),c.begin()+6,c.end(),[&](int x,int y){return S[a][x]>S[a][y];});for(int i=0;i<6;i++)par[fd(a)]=fd(c[i]);}
vector<vector<int>> cl(n);for(int a=0;a<n;a++)cl[fd(a)].push_back(a);int big=0,cov=0;for(auto&cv:cl)if(cv.size()>=5){big++;cov+=cv.size();}
if(big>=4&&cov>=.8*n){
'''+rep+r'''const double al=1/(Q+.9*100*(n-1));auto w=[&](int a,int b){return al*S[a][b]-.002*R[a][b];};
double sI=0,sO=0,nI=0,nO=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){if(fd(a)==fd(b)){sI+=w(a,b);nI++;}else{sO+=w(a,b);nO++;}}const double beta=(nI?sI/nI:0)-(nO?sO/nO:0);
auto sl=[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;};
vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),sl);vector<int> sr(n);vector<long double> gO(n+1,0),gP(n+1,0);for(int i=0;i<n;i++){sr[sm[i]]=i;gO[i+1]=gO[i]+o[sm[i]];gP[i+1]=gP[i]+pin[sm[i]];}
auto rreg=[&](const vector<int>&g){long double CO=0,CP=0;for(int x:g){CO+=o[x];CP+=pin[x];}int L=0,H=n;while(L<H){int md=(L+H)/2,z=sm[md];if((long double)o[z]*CP<CO*pin[z])L=md+1;else H=md;}
long double rg=0;for(int x:g){int i=sr[x],lo=i<L?i+1:L,hi=i<L?L:i;long double so=gO[hi]-gO[lo],sp=gP[hi]-gP[lo];for(int y:g){int j=sr[y];if(j>=lo&&j<hi){so-=o[y];sp-=pin[y];}}rg+=i<L?so*pin[x]-o[x]*sp:o[x]*sp-so*pin[x];}return (double)(rg/B);};
vector<pair<long double,vector<int>>> runs;
for(auto&cv:cl){if(cv.empty())continue;vector<int> c=cv;sort(c.begin(),c.end(),sl);int m=c.size();vector<double> f(m+1,1e300);vector<int> fr(m+1,0);f[0]=0;
for(int j=1;j<=m;j++)for(int i=j-1;i>=0;i--){double v=f[i]+beta+rreg(vector<int>(c.begin()+i,c.begin()+j));if(v<f[j]){f[j]=v;fr[j]=i;}}
for(int j=m;j>0;j=fr[j]){vector<int> g(c.begin()+fr[j],c.begin()+j),bo=g;int k=g.size();
if(k>=2&&k<=12){vector<double> D((size_t)k<<k,-1e300);vector<int> P((size_t)k<<k,-1);vector<long double> mo(1<<k,0);for(int s2=1;s2<(1<<k);s2++)mo[s2]=mo[s2&(s2-1)]+o[g[__builtin_ctz(s2)]];
for(int i=0;i<k;i++)D[(size_t)(1<<i)*k+i]=0;for(int s2=1;s2<(1<<k);s2++)for(int i=0;i<k;i++){double v=D[(size_t)s2*k+i];if(v<-1e299)continue;for(int q=0;q<k;q++)if(!(s2>>q&1)){size_t t=(size_t)(s2|1<<q)*k+q;double nv=v+w(g[i],g[q])-(double)(pin[g[q]]*mo[s2]/B);if(nv>D[t]){D[t]=nv;P[t]=i;}}}
int F=(1<<k)-1,bi=0;for(int i=1;i<k;i++)if(D[(size_t)F*k+i]>D[(size_t)F*k+bi])bi=i;bo.clear();for(int s2=F,i=bi;i>=0;){bo.push_back(g[i]);int pi=P[(size_t)s2*k+i];s2^=1<<i;i=pi;}reverse(bo.begin(),bo.end());}
long double CO=0,CP=0;for(int x:bo){CO+=o[x];CP+=pin[x];}runs.push_back({CO/max((long double)1e-9,CP),bo});}}
sort(runs.begin(),runs.end(),[](const pair<long double,vector<int>>&a,const pair<long double,vector<int>>&b){return a.first<b.first;});vector<int> pr;for(auto&rn:runs)for(int x:rn.second)pr.push_back(x);
clOk=setStart(rep(pr));}if(getenv("ROUTE_CLDIAG"))cerr<<"{\"cl\":"<<clOk<<",\"big\":"<<big<<",\"sc\":"<<(clOk?score(bestE):0.)<<",\"t\":"<<elapsed()<<"}\n";}
'''
s=s.replace(a,blk+'if(!clOk&&n>22&&!corrFam&&!(getenv("ROUTE_FB")',1)
a2='if((pathFam||spNew)&&!getenv("ROUTE_FINISH_SECONDS"))finishReserve=.6;'
assert s.count(a2)==1
s=s.replace(a2,'if((pathFam||spNew||clOk)&&!getenv("ROUTE_FINISH_SECONDS"))finishReserve=.6;',1)
s=s.replace('double epochLength=((pathFam||spNew)?','double epochLength=((pathFam||spNew||clOk)?',1)
open(sys.argv[1],'w').write(s)
