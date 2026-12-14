// cb: constructive band beam along Smith order. usage: cb < instance  (env CB_W width, CB_D band, CB_LAM cost weight, CB_GREF)
// Builds the order position by position. Candidates: unplaced agents among the first D unplaced Smith ranks (window-legal),
// plus agents whose deadline is near. Priority = alpha*G - .002E - LAM*(C_prefix + O_prefix*P_rest + Csmith(rest))/B.
#include <bits/stdc++.h>
#include <cmath>
#include <unordered_set>
using namespace std;typedef long long ll;typedef unsigned long long ull;
static int gc(){static char b[1<<16];static int p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
int n;ll L0,B;
struct St{array<ull,8> placed;int last,front;ll O,P_pre,C;double G,E;ll cross;double pri;ull h;int parent,agent;};
int main(){
 n=num();L0=(ll)num();B=(ll)num();vector<double>q(n);vector<ll>o(n),pi(n),po(n);double Q=0;
 for(int i=0;i<n;i++){q[i]=num();o[i]=(ll)num();pi[i]=(ll)num();po[i]=(ll)num();Q+=q[i];}
 vector<double>S(n*n),R(n*n);for(auto&x:S)x=num();for(auto&x:R)x=num();
 int m=num();vector<vector<int>>in(n);for(int k=0;k<m;k++){int u=num()-1,v=num()-1;in[v].push_back(u);}
 vector<int>l(n),r(n);for(int i=0;i<n;i++){l[i]=num()-1;r[i]=num()-1;}
 int W=getenv("CB_W")?atoi(getenv("CB_W")):400,D=getenv("CB_D")?atoi(getenv("CB_D")):24;double LAM=getenv("CB_LAM")?atof(getenv("CB_LAM")):1.0;
 double Gref=getenv("CB_GREF")?atof(getenv("CB_GREF")):0.85*100*(n-1);double alpha=1.0/(Q+Gref);
 vector<int>sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)o[a]*pi[b]<(__int128)o[b]*pi[a];});
 vector<int>rk(n);for(int k=0;k<n;k++)rk[sm[k]]=k;
 // Smith-order cost of a set = sum over pairs a<b in rank of o_a p_b. For set "rest" = all minus prefix:
 // Csm(rest) = Csm(all) - sum_{x in prefix} (p_x*Obefore_all[x] + o_x*Pafter_all[x]) + PP(prefix)  (PP = prefix-prefix pairs in rank order)
 vector<ll>Ob(n),Pa(n);{ll s=0;for(int k=0;k<n;k++){Ob[sm[k]]=s;s+=o[sm[k]];}s=0;for(int k=n-1;k>=0;k--){Pa[sm[k]]=s;s+=pi[sm[k]];}}
 __int128 CsmAll=0;{ll s=0;for(int k=0;k<n;k++){CsmAll+=(__int128)s*pi[sm[k]];s+=o[sm[k]];}}
 ll Ptot=0,constC=0;for(int i=0;i<n;i++){Ptot+=pi[i];constC+=po[i]*o[i];}
 vector<ull>hz(n);{ull h=88172645463325252ULL;for(int i=0;i<n;i++){h^=h<<13;h^=h>>7;h^=h<<17;hz[i]=h;}}
 vector<St>cur(1);cur[0].placed={};cur[0].last=-1;cur[0].front=0;cur[0].O=0;cur[0].P_pre=0;cur[0].C=0;cur[0].G=0;cur[0].E=0;cur[0].cross=0;cur[0].h=0;cur[0].parent=-1;cur[0].agent=-1;
 vector<vector<pair<int,int>>> hist; // per depth: (parent index, agent)
 auto isP=[&](const St&s,int u){return (s.placed[u>>6]>>(u&63))&1ULL;};
 for(int k=0;k<n;k++){
  vector<St>nx;nx.reserve(cur.size()*D);
  for(int si=0;si<(int)cur.size();si++){const St&s=cur[si];
   // forced agent: unplaced with r<=k
   int forced=-1,nf=0;
   // candidates
   static vector<int> cand;cand.clear();
   for(int t=s.front,c=0;t<n&&c<D;t++){int u=sm[t];if(isP(s,u))continue;c++;cand.push_back(u);}
   for(int u=0;u<n;u++)if(!isP(s,u)&&r[u]<=k+1){if(r[u]<=k){forced=u;nf++;}if(find(cand.begin(),cand.end(),u)==cand.end())cand.push_back(u);}
   if(nf>1)continue;
   if(forced>=0){cand.assign(1,forced);}
   for(int u:cand){if(l[u]>k||r[u]<k)continue;bool ok=true;for(int v:in[u])if(!isP(s,v)){ok=false;break;}if(!ok)continue;
    St t=s;t.placed[u>>6]|=1ULL<<(u&63);
    t.C=s.C+pi[u]*(L0+s.O);t.O=s.O+o[u];t.P_pre=s.P_pre+pi[u];
    if(s.last>=0){t.G=s.G+S[s.last*n+u];t.E=s.E+R[s.last*n+u];}
    // prefix-prefix rank pairs update: pairs (u, y in prefix)
    ll ob=0,pa=0;// sum o over prefix with rank<rk[u], sum p over prefix with rank>rk[u]
    // prefix contains all ranks < front except none; plus scattered in [front, front+...)
    // ranks < s.front are all placed:
    // sum o over ranks<min(front,rk) computed via Ob of sm[front] boundary
    int fr=s.front;
    if(rk[u]<=fr){ob=Ob[u];} else {ob=(fr<n?Ob[sm[fr]]:0);for(int x=fr;x<rk[u];x++)if(isP(s,sm[x]))ob+=o[sm[x]];}
    for(int x=max(fr,rk[u]+1);x<n&&x<fr+4*D+64;x++)if(isP(s,sm[x]))pa+=pi[sm[x]];
    t.cross=s.cross+pi[u]*ob+o[u]*pa; // PP(prefix)
    while(t.front<n&&isP(t,sm[t.front]))t.front++;
    __int128 rest=CsmAll; // Csm(rest)=CsmAll - sum_{x in prefix}(p_x Ob_x + o_x Pa_x) + PP
    // maintain sumContrib in cross? store separately via G slot: compute incrementally
    t.h=s.h^hz[u];t.agent=u;t.parent=si;t.last=u;
    // contribution accumulate in 'pri' temporarily
    double contrib=0;(void)contrib;
    nx.push_back(t);
    // store prefix contribution sum in E? use separate vector below
    (void)rest;
   }
  }
  if(nx.empty()){fprintf(stderr,"dead at %d\n",k);return 1;}
  // compute priorities: need sum_{x in prefix}(p_x Ob_x + o_x Pa_x): recompute incrementally via parent chain value
  static vector<double> contribCur,contribNext;if(k==0)contribCur.assign(1,0);
  contribNext.assign(nx.size(),0);
  for(size_t i=0;i<nx.size();i++){St&t=nx[i];int u=t.agent;
   double cs=contribCur[t.parent]+(double)pi[u]*Ob[u]+(double)o[u]*Pa[u];contribNext[i]=cs;
   double csmRest=(double)CsmAll-cs+(double)t.cross;
   double Pr=(double)(Ptot-t.P_pre);
   double Cest=(double)t.C+(double)(L0+t.O)*Pr+csmRest+(double)constC;
   t.pri=alpha*t.G-.002*t.E-LAM*Cest/B;}
  // dedup by (hash,last)
  vector<int> idx(nx.size());iota(idx.begin(),idx.end(),0);
  sort(idx.begin(),idx.end(),[&](int a,int b){return nx[a].pri>nx[b].pri;});
  unordered_set<ull> seen;seen.reserve(W*4);vector<St> keep;vector<double> kc;vector<pair<int,int>> hk;
  for(int i:idx){ull key=nx[i].h*1000003ULL^(ull)(nx[i].last+1)*0x9E3779B97F4A7C15ULL;if(!seen.insert(key).second)continue;
   keep.push_back(nx[i]);kc.push_back(contribNext[i]);hk.push_back({nx[i].parent,nx[i].agent});if((int)keep.size()>=W)break;}
  for(size_t i=0;i<keep.size();i++)keep[i].parent=(int)i; // parent index for next depth refers to this vector
  hist.push_back(hk);cur.swap(keep);contribCur=kc;
 }
 // pick best full by true score, reconstruct
 auto trueScore=[&](const vector<int>&p){ll T=L0;__int128 C=0;double G=0,E=0;for(int k=0;k<n;k++){int u=p[k];C+=(__int128)pi[u]*T+(__int128)po[u]*o[u];T+=o[u];if(k){G+=S[p[k-1]*n+u];E+=R[p[k-1]*n+u];}}
  if(C>B)return 0.0;double U=Q+100.0*(n-1);return 100*(U>0?(Q+G)/U:1.)*exp(-(double)C/B-.002*E);};
 double best=-1;vector<int>bp;
 for(int i=0;i<(int)cur.size();i++){vector<int>p(n);int idx=i;for(int k=n-1;k>=0;k--){p[k]=hist[k][idx].second;idx=hist[k][idx].first;}
  double sc=trueScore(p);if(sc>best){best=sc;bp=p;}}
 fprintf(stderr,"cb score %.4f (W=%d D=%d LAM=%.2f)\n",best,W,D,LAM);
 for(int k=0;k<n;k++)printf("%d%c",bp[k]+1,k+1==n?'\n':' ');
}
