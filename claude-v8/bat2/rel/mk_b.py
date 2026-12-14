# v14b2b: v14s4 + EAX AB-cycle recombination of the beam's own valid orders (all rounds/probes) before the annealer; Smith-cost-aware subtour patching
import sys
s=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read()
a='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
assert s.count(a)==1
a0='if(!exact&&n>1){\nstruct XS'
assert s.count(a0)==1
s=s.replace(a0,'vector<vector<int>> ePool;int eaxW=0,eaxK=0;'+a0,1)
t='Eval z=eval(cp);if(z.c>B)return -1.;lastC=z.c;'
assert s.count(t)==1
s=s.replace(t,'Eval z=eval(cp);if(z.c>B)return -1.;ePool.push_back(cp);lastC=z.c;',1)
anc='p=found?best:minP;cur=eval(p);refresh(0,n-1);\nauto at='
assert s.count(anc)==1
blk=r'''{const double EXS=getenv("ROUTE_EAXSEC")?atof(getenv("ROUTE_EAXSEC")):.15;if(ePool.size()>1&&found&&EXS>0){const double e0=elapsed();vector<int> sA(n+1),pB(n+1),sB(n+1);uint64_t rs=88172645463325252ULL;auto rnd=[&](){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;};
const double al=1/(Q+bestE.g);auto w=[&](int a,int b){return a==n||b==n?0.:al*S[a][b]-.002*R[a][b];};
auto patch=[&](vector<int> sc)->vector<int>{vector<int> cm(n+1,-1);int nc=0;vector<vector<int>> cy;for(int s0=0;s0<=n;s0++)if(cm[s0]<0){vector<int> c;int x=s0;while(cm[x]<0){cm[x]=nc;c.push_back(x);x=sc[x];}cy.push_back(c);nc++;}
for(int ci=0;ci<nc;ci++){if(ci==cm[n])continue;vector<int> mp;for(int x=sc[n];x!=n;x=sc[x])mp.push_back(x);int M=mp.size();vector<double> pO(M+1,0),sP(M+2,0);for(int i=0;i<M;i++)pO[i+1]=pO[i]+o[mp[i]];for(int i=M-1;i>=0;i--)sP[i]=sP[i+1]+pin[mp[i]];
double OX=0,PX=0;for(int u:cy[ci]){OX+=o[u];PX+=pin[u];}double bd=-1e300;int ba=0,bc=0;
for(int i=0;i<=M;i++){int a=i?mp[i-1]:n,b=i<M?mp[i]:n;double dc=(PX*pO[i]+OX*sP[i])/B,wab=w(a,b);for(int c:cy[ci]){double d=w(a,sc[c])+w(c,b)-wab-w(c,sc[c])-dc;if(d>bd){bd=d;ba=a;bc=c;}}}
int b=sc[ba],d=sc[bc];sc[ba]=d;sc[bc]=b;}
vector<int> v;for(int x=sc[n];x!=n&&(int)v.size()<n;x=sc[x])v.push_back(x);return v;};
auto chk=[&](const vector<int>&c){eaxK++;if((int)c.size()!=n)return;vector<int> ps(n);for(int k=0;k<n;k++)ps[c[k]]=k;for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])return;for(int v:out[u])if(ps[u]>=ps[v])return;}Eval z=eval(c);if(z.c<=B&&score(z)>score(bestE)+1e-12){best=c;bestE=z;eaxW++;}};
for(size_t ia=0;ia<ePool.size();ia++)for(size_t ib=0;ib<ePool.size();ib++){if(ia==ib||elapsed()>e0+EXS)continue;auto&A=ePool[ia];auto&Bo=ePool[ib];
sA[n]=A[0];sB[n]=Bo[0];for(int k=0;k+1<n;k++){sA[A[k]]=A[k+1];sB[Bo[k]]=Bo[k+1];}sA[A[n-1]]=n;sB[Bo[n-1]]=n;for(int x=0;x<=n;x++)pB[sB[x]]=x;
vector<int> sn(n+1,0);vector<vector<int>> ab;for(int u=0;u<=n;u++){if(sn[u])continue;if(pB[sA[u]]==u){sn[u]=1;continue;}vector<int> c;for(int x=u;!sn[x];x=pB[sA[x]]){sn[x]=1;c.push_back(x);}ab.push_back(c);}
int K=ab.size();for(int t=0;t<K+48&&elapsed()<e0+EXS;t++){vector<int> sc=sA;bool any=0;for(int ci=0;ci<K;ci++)if(t<K?ci==t:rnd()%3==0){any=1;for(int u:ab[ci]){int v=sA[u];sc[pB[v]]=v;}}if(any)chk(patch(sc));}}}}
'''
s=s.replace(anc,blk+anc,1)
d='cerr<<"{\\"valid\\":"<<(valid?"true":"false")'
assert s.count(d)==1
s=s.replace(d,'cerr<<"{\\"eaxW\\":"<<eaxW<<",\\"eaxK\\":"<<eaxK<<",\\"pool\\":"<<ePool.size()<<"}\\n";'+d,1)
open(sys.argv[1],'w').write(s)
