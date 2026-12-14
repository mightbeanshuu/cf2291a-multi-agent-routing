// eax.cpp: EAX / AB-cycle recombination kill test for directed Hamiltonian paths (dummy node closes the cycle).
// usage: eax INSTANCE OUTPREFIX ORDER1 ORDER2 ...    writes OUTPREFIX_<i>.out for the top EX_TOP distinct children (by exact score)
// env: EX_MODE 1 = every single AB-cycle; 2 = random unions of AB-cycles (EX_RAND per pair); EX_TOP (5); EX_SEED
// Subtour patching: insert subtour (broken at any internal edge) between any adjacent pair of the main path;
// choice by exact link delta + exact insertion cost delta relative to the main path (Smith-cost-aware).
#include "common.h"
static double sc(const Ev&z){return scv(z);}
static double alpha;
static inline double w(int a,int b){if(a==n||b==n)return 0;return alpha*S[(size_t)a*n+b]-.002*R[(size_t)a*n+b];}
// patch succ (size n+1, node n = dummy) into one cycle; returns order
static vector<int> patch(vector<int> succ){
 const int N=n+1;vector<int> comp(N,-1);int nc=0;vector<vector<int>> cyc;
 for(int s=0;s<N;s++)if(comp[s]<0){vector<int> c;int x=s;while(comp[x]<0){comp[x]=nc;c.push_back(x);x=succ[x];}cyc.push_back(c);nc++;}
 int mainc=comp[n];vector<char> inMain(N,0);for(int x:cyc[mainc])inMain[x]=1;
 vector<int> order(nc);iota(order.begin(),order.end(),0);sort(order.begin(),order.end(),[&](int a,int b){return cyc[a].size()<cyc[b].size();});
 for(int ci:order){if(ci==mainc)continue;const vector<int>&U=cyc[ci];
  // main path from dummy: prefix O and suffix pin
  vector<int> mp;int x=succ[n];while(x!=n){mp.push_back(x);x=succ[x];}
  int M=mp.size();vector<int> pos(N,-1);for(int i=0;i<M;i++)pos[mp[i]]=i;
  vector<ll> preO(M+1,0),sufP(M+2,0);for(int i=0;i<M;i++)preO[i+1]=preO[i]+o[mp[i]];for(int i=M-1;i>=0;i--)sufP[i]=sufP[i+1]+pin[mp[i]];
  ll OX=0,PX=0;for(int u:U){OX+=o[u];PX+=pin[u];}
  double bestD=-1e300;int ba=-1,bc=-1;
  // insertion slot: between main position i-1 and i (i=0..M): a = (i?mp[i-1]:n), b = (i<M?mp[i]:n)
  for(int i=0;i<=M;i++){int a=i?mp[i-1]:n,b=i<M?mp[i]:n;double dc=((double)PX*preO[i]+(double)OX*sufP[i])/(double)B;double wab=w(a,b);
   for(int c:U){int d=succ[c];double del=w(a,d)+w(c,b)-wab-w(c,d)-dc;if(del>bestD){bestD=del;ba=a;bc=c;}}}
  int a=ba,b=succ[a],c=bc,d=succ[c];succ[a]=d;succ[c]=b;for(int u:U)inMain[u]=1;
 }
 vector<int> res;int x=succ[n];while(x!=n&&(int)res.size()<=n){res.push_back(x);x=succ[x];}return res;
}
int main(int argc,char**argv){
 readInst(argv[1]);
 string pre=argv[2];vector<vector<int>> ords;vector<double> psc;
 for(int i=3;i<argc;i++){FILE*af=fopen(argv[i],"r");if(!af)continue;vector<int> od(n);bool ok=true;for(int k=0;k<n;k++){if(fscanf(af,"%d",&od[k])!=1){ok=false;break;}od[k]--;}fclose(af);if(!ok)continue;Ev z=evalo(od);if(!z.ok)continue;ords.push_back(od);psc.push_back(sc(z));}
 int K=ords.size();int bp=max_element(psc.begin(),psc.end())-psc.begin();double bestP=psc[bp];
 {Ev z=evalo(ords[bp]);alpha=1.0/(Q+z.g);}
 const int REP=(int)envd("EX_REP",1),MINC=(int)envd("EX_MINC",1);long long repaired=0;map<int,int> csz;const int MODE=(int)envd("EX_MODE",1),TOP=(int)envd("EX_TOP",5),RND=(int)envd("EX_RAND",200);mt19937_64 rng((uint64_t)envd("EX_SEED",1));
 map<double,vector<int>,greater<double>> topc;long long kids=0,valid=0,why[5]={0},better=0,nearP=0;double bestK=0;long long cycTot=0,cycPairs=0;
 auto consider=[&](const vector<int>&ch0,double parentScore){kids++;vector<int> ch=ch0;Ev z=evalo(ch);if(!z.ok){why[z.why]++;if(!REP||z.why==1||z.why==4)return;ch=repairOrder(ch0);z=evalo(ch);if(!z.ok)return;repaired++;}valid++;double s=sc(z);if(s>bestK)bestK=s;if(s>bestP)better++;if(s>parentScore*(1-1e-3))nearP++;
  if((int)topc.size()<TOP||s>topc.rbegin()->first){bool dup=false;for(auto&kv:topc)if(fabs(kv.first-s)<1e-9)dup=true;if(!dup){topc[s]=ch;if((int)topc.size()>TOP)topc.erase(prev(topc.end()));}}};
 for(int ia=0;ia<K;ia++)for(int ib=0;ib<K;ib++){if(ia==ib)continue;const auto&A=ords[ia],&Bo=ords[ib];
  vector<int> sA(n+1),pB(n+1);sA[n]=A[0];for(int k=0;k+1<n;k++)sA[A[k]]=A[k+1];sA[A[n-1]]=n;
  {vector<int> sB(n+1);sB[n]=Bo[0];for(int k=0;k+1<n;k++)sB[Bo[k]]=Bo[k+1];sB[Bo[n-1]]=n;for(int x=0;x<=n;x++)pB[sB[x]]=x;}
  // sigma(u) = predB(succA(u)); cycles of sigma excluding fixed points (common edges)
  vector<int> seen(n+1,0);vector<vector<int>> abc;
  for(int u=0;u<=n;u++){if(seen[u])continue;int s2=pB[sA[u]];if(s2==u){seen[u]=1;continue;}vector<int> c;int x=u;while(!seen[x]){seen[x]=1;c.push_back(x);x=pB[sA[x]];}abc.push_back(c);}
  cycTot+=abc.size();cycPairs++;for(auto&c:abc)csz[c.size()<4?c.size():c.size()<16?4:c.size()<64?16:c.size()<256?64:256]++;
  auto apply=[&](const vector<int>&sel){vector<int> s=sA;for(int ci:sel)for(int u:abc[ci]){int v=sA[u];s[pB[v]]=v;}return patch(s);};
  if(MODE==1){for(int ci=0;ci<(int)abc.size();ci++)if((int)abc[ci].size()>=MINC)consider(apply({ci}),psc[ia]);}
  else{for(int t=0;t<RND;t++){vector<int> sel;double pr=uniform_real_distribution<double>(.05,.5)(rng);for(int ci=0;ci<(int)abc.size();ci++)if(uniform_real_distribution<double>(0,1)(rng)<pr)sel.push_back(ci);if(sel.empty())continue;consider(apply(sel),psc[ia]);}}
 }
 int i=0;for(auto&kv:topc){string fn=pre+"_"+to_string(i++)+".out";FILE*g=fopen(fn.c_str(),"w");for(int k=0;k<n;k++)fprintf(g,"%d ",kv.second[k]+1);fprintf(g,"\n");fclose(g);}
 printf("cycle sizes:");for(auto&kv:csz)printf(" %d+:%d",kv.first,kv.second);printf("\n");
 printf("repaired=%lld ",repaired);printf("K=%d bestParent=%.4f meanABcycles=%.1f kids=%lld valid=%lld (bad: perm %lld win %lld prec %lld budget %lld) bestKid=%.4f (%.3f%%) better=%lld nearParent(.1%%)=%lld\n",
  K,bestP,(double)cycTot/max(1LL,cycPairs),kids,valid,why[1],why[2],why[3],why[4],bestK,100*(bestK/bestP-1),better,nearP);
}
