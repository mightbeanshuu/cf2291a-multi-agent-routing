// cb2: faster constructive band beam (rank-space bitsets, deadline lists, exact budget pruning).
// usage: cb2 < instance   env CB_W CB_D CB_LAM CB_SEC
#include <bits/stdc++.h>
#include <cmath>
#include <unordered_set>
using namespace std;typedef long long ll;typedef unsigned long long ull;
static int gc(){static char b[1<<16];static int p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}

// ---- reusable core ----
struct CBInput{int n;ll L0,B;double Q;const vector<ll>*o,*pi,*po;const vector<double>*S,*R;const vector<vector<int>>*in;const vector<int>*l,*r;};
static vector<int> bandBeam(const CBInput&I,int W,int D,double LAM,double Gref){
 int n=I.n;const auto&o=*I.o;const auto&pi=*I.pi;const auto&po=*I.po;const auto&S=*I.S;const auto&R=*I.R;const auto&in=*I.in;const auto&l=*I.l;const auto&r=*I.r;
 ll L0=I.L0,B=I.B;double alpha=1.0/(I.Q+Gref);
 vector<int>sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pi[b],y=(__int128)o[b]*pi[a];return x!=y?x<y:a<b;});
 vector<int>rk(n);for(int k=0;k<n;k++)rk[sm[k]]=k;
 vector<ll>Ob(n),Pa(n);{ll s=0;for(int k=0;k<n;k++){Ob[sm[k]]=s;s+=o[sm[k]];}s=0;for(int k=n-1;k>=0;k--){Pa[sm[k]]=s;s+=pi[sm[k]];}}
 double CsmAll=0;{ll s=0;for(int k=0;k<n;k++){CsmAll+=(double)s*pi[sm[k]];s+=o[sm[k]];}}
 ll Ptot=0;double constC=0;for(int i=0;i<n;i++){Ptot+=pi[i];constC+=(double)po[i]*o[i];}
 vector<vector<int>>byR(n+1);for(int u=0;u<n;u++)byR[min(n,max(0,r[u]))].push_back(u);
 vector<ull>hz(n);{ull h=88172645463325252ULL;for(int i=0;i<n;i++){h^=h<<13;h^=h>>7;h^=h<<17;hz[i]=h;}}
 const int WD=(n+63)/64;const int LOOK=12;
 struct St{array<ull,8> pr;int last,front;ll O,P,C;double G,E,cross,contrib,pri;ull h;int parent,agent;};
 auto isP=[&](const St&s,int rank){return (s.pr[rank>>6]>>(rank&63))&1ULL;};
 vector<St>cur(1);{St&z=cur[0];z.pr={};z.last=-1;z.front=0;z.O=0;z.P=0;z.C=0;z.G=0;z.E=0;z.cross=0;z.contrib=0;z.h=0;z.parent=-1;z.agent=-1;}
 vector<vector<pair<int,int>>> hist;hist.reserve(n);
 vector<St>nx;vector<int>cand;vector<int>idx;unordered_set<ull>seen;
 for(int k=0;k<n;k++){
  nx.clear();
  for(int si=0;si<(int)cur.size();si++){const St&s=cur[si];
   cand.clear();int forced=-1,nf=0;bool dead=false;
   for(int u:byR[k])if(!isP(s,rk[u])){forced=u;nf++;}
   if(nf>1)continue;
   int cntj[16]={0};{int cnt=nf;cntj[0]=cnt;for(int j=1;j<=LOOK;j++){if(k+j<n)for(int u:byR[k+j])if(!isP(s,rk[u]))cnt++;cntj[j]=cnt;if(cnt>j+1){dead=true;break;}}}
   if(dead)continue;
   if(forced>=0)cand.push_back(forced);
   else{
    for(int t=s.front,c=0,sc=0;t<n&&c<D&&sc<n;t++){if(isP(s,t))continue;sc++;int a=sm[t];if(l[a]>k)continue;bool pk=true;for(int v:in[a])if(!isP(s,rk[v])){pk=false;break;}if(!pk)continue;c++;cand.push_back(a);}
    for(int j=1;j<=LOOK&&k+j<n;j++)for(int u:byR[k+j])if(!isP(s,rk[u])&&find(cand.begin(),cand.end(),u)==cand.end())cand.push_back(u);
   }
   for(int u:cand){if(l[u]>k||r[u]<k)continue;bool ok=true;for(int j=1;j<=LOOK;j++)if(cntj[j]-(r[u]<=k+j?1:0)>j){ok=false;break;}if(!ok)continue;for(int v:in[u])if(!isP(s,rk[v])){ok=false;break;}if(!ok)continue;
    St t=s;int ru=rk[u];t.pr[ru>>6]|=1ULL<<(ru&63);
    t.C=s.C+pi[u]*(L0+s.O);t.O=s.O+o[u];t.P=s.P+pi[u];
    if(s.last>=0){t.G=s.G+S[(size_t)s.last*n+u];t.E=s.E+R[(size_t)s.last*n+u];}
    // ob = sum o over placed ranks < ru ; pa = sum p over placed ranks > ru
    double ob=(s.front<n?(double)Ob[sm[min(s.front,n-1)]]:0.0),pa=0;
    if(ru<s.front)ob=(double)Ob[u];
    for(int w=s.front>>6;w<WD;w++){ull bits=s.pr[w];if(w==(s.front>>6))bits&=~0ULL<<(s.front&63);
     while(bits){int b=__builtin_ctzll(bits);bits&=bits-1;int rr=w*64+b;int a=sm[rr];if(rr<ru)ob+=o[a];else if(rr>ru)pa+=pi[a];}}
    t.cross=s.cross+pi[u]*ob+o[u]*pa;
    t.contrib=s.contrib+(double)pi[u]*Ob[u]+(double)o[u]*Pa[u];
    while(t.front<n&&isP(t,t.front))t.front++;
    double csmRest=CsmAll-t.contrib+t.cross;double Cest=(double)t.C+(double)(L0+t.O)*(double)(Ptot-t.P)+csmRest+constC;
    if(Cest>(double)B*(1+1e-12))continue;
    t.pri=alpha*t.G-.002*t.E-LAM*Cest/B;t.h=s.h^hz[u];t.agent=u;t.parent=si;t.last=u;
    nx.push_back(t);
   }
  }
  if(nx.empty())return {};
  idx.resize(nx.size());iota(idx.begin(),idx.end(),0);
  int keepN=min((int)nx.size(),W*3);
  partial_sort(idx.begin(),idx.begin()+keepN,idx.end(),[&](int a,int b){return nx[a].pri>nx[b].pri;});
  seen.clear();vector<St> keep;keep.reserve(W);vector<pair<int,int>> hk;hk.reserve(W);
  for(int ii=0;ii<keepN&&(int)keep.size()<W;ii++){int i=idx[ii];ull key=nx[i].h*1000003ULL^(ull)(nx[i].last+1)*0x9E3779B97F4A7C15ULL;if(!seen.insert(key).second)continue;keep.push_back(nx[i]);hk.push_back({nx[i].parent,nx[i].agent});}
  hist.push_back(hk);cur.swap(keep);
 }
 int bi=0;double bv=-1e300;for(int i=0;i<(int)cur.size();i++)if(cur[i].pri>bv){bv=cur[i].pri;bi=i;}
 vector<int>p(n);int id=bi;for(int k=n-1;k>=0;k--){p[k]=hist[k][id].second;id=hist[k][id].first;}
 return p;
}
#ifndef CB_NO_MAIN
int main(){
 int n=num();ll L0=(ll)num(),B=(ll)num();vector<double>q(n);vector<ll>o(n),pi(n),po(n);double Q=0;
 for(int i=0;i<n;i++){q[i]=num();o[i]=(ll)num();pi[i]=(ll)num();po[i]=(ll)num();Q+=q[i];}
 vector<double>S((size_t)n*n),R((size_t)n*n);for(auto&x:S)x=num();for(auto&x:R)x=num();
 int m=num();vector<vector<int>>in(n);for(int k=0;k<m;k++){int u=num()-1,v=num()-1;in[v].push_back(u);}
 vector<int>l(n),r(n);for(int i=0;i<n;i++){l[i]=num()-1;r[i]=num()-1;}
 int W=getenv("CB_W")?atoi(getenv("CB_W")):400,D=getenv("CB_D")?atoi(getenv("CB_D")):24;double LAM=getenv("CB_LAM")?atof(getenv("CB_LAM")):1.5;
 CBInput I{n,L0,B,Q,&o,&pi,&po,&S,&R,&in,&l,&r};
 auto t0=chrono::steady_clock::now();vector<int>p=bandBeam(I,W,D,LAM,0.85*100*(n-1));
 double sec=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 if(p.empty()){fprintf(stderr,"cb2 dead (%.2fs)\n",sec);for(int k=0;k<n;k++)printf("%d ",k+1);printf("\n");return 0;}
 fprintf(stderr,"cb2 %.2fs\n",sec);for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
#endif
