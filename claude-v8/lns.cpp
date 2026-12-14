// lns.cpp: window re-optimisation of a given order with the fast beam (fb.h) on sub-instances.
// usage: lns INSTANCE ORDER [M=64] [W=2000] [PASSES=1] [STRIDE=M/2]   -> order on stdout, log on stderr
#include <bits/stdc++.h>
using namespace std;
#define FBX 1
#include "fb.h"
int n;long long L0,B;double Q;vector<long long> o,pin,pout;vector<double> S,R;vector<int> l,r;vector<vector<int>> preds;
struct Ev{double g,e;long long c;};
Ev eval(const vector<int>&p){Ev z{0,0,0};long long ctx=L0;for(int k=0;k<n;k++){z.c+=pin[p[k]]*ctx+pout[p[k]]*o[p[k]];ctx+=o[p[k]];if(k){z.g+=S[(size_t)p[k-1]*n+p[k]];z.e+=R[(size_t)p[k-1]*n+p[k]];}}return z;}
double obj(const Ev&z){return log(Q+z.g)-(double)z.c/(double)B-.002*z.e;}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");fscanf(f,"%d %lld %lld",&n,&L0,&B);o.resize(n);pin.resize(n);pout.resize(n);Q=0;for(int i=0;i<n;i++){double q;fscanf(f,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)fscanf(f,"%lf",&x);for(auto&x:R)fscanf(f,"%lf",&x);
 int m;fscanf(f,"%d",&m);preds.assign(n,{});for(int i=0;i<m;i++){int a,b;fscanf(f,"%d %d",&a,&b);preds[b-1].push_back(a-1);}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 vector<int> p(n);f=fopen(argv[2],"r");for(int i=0;i<n;i++){fscanf(f,"%d",&p[i]);p[i]--;}fclose(f);
 const int M=argc>3?atoi(argv[3]):64,W=argc>4?atoi(argv[4]):2000,PASSES=argc>5?atoi(argv[5]):1,STRIDE=argc>6?atoi(argv[6]):max(1,M/2);
 fbHT=getenv("FB_HT")?atof(getenv("FB_HT")):.5;fbHB=getenv("FB_HB")?atoi(getenv("FB_HB")):64;fbHK=12;
 Ev cur=eval(p);const double start=obj(cur);clock_t t0=clock();int wins=0,calls=0,fails=0;
 for(int pass=0;pass<PASSES;pass++){int winsP=0;
  for(int a=(pass%2?STRIDE/2:0);a<n;a+=STRIDE){const int b=min(n,a+M);const int mm=b-a;if(mm<4)break;
   const bool hs=a>0,he=b<n;const int N=mm+(hs?1:0)+(he?1:0),off=hs?1:0;const int iS=mm,iE=mm+(hs?1:0);
   vector<long long> so(N),sp(N),spo(N);vector<double> SS((size_t)N*N,0),RR((size_t)N*N,0);vector<int> sl(N),sr(N);vector<vector<int>> spr(N);
   vector<int> loc(n,-1);for(int k=0;k<mm;k++){int x=p[a+k];loc[x]=k;so[k]=o[x];sp[k]=pin[x];spo[k]=pout[x];sl[k]=max(0,l[x]-a)+off;sr[k]=min(mm-1,r[x]-a)+off;}
   for(int k=0;k<mm;k++){int x=p[a+k];for(int k2=0;k2<mm;k2++)if(k!=k2){SS[(size_t)k*N+k2]=S[(size_t)x*n+p[a+k2]];RR[(size_t)k*N+k2]=R[(size_t)x*n+p[a+k2]];}
    for(int u:preds[x])if(loc[u]>=0)spr[k].push_back(loc[u]);}
   if(hs){so[iS]=0;sp[iS]=1;spo[iS]=0;sl[iS]=sr[iS]=0;for(int k=0;k<mm;k++){SS[(size_t)iS*N+k]=S[(size_t)p[a-1]*n+p[a+k]];RR[(size_t)iS*N+k]=R[(size_t)p[a-1]*n+p[a+k]];}}
   if(he){so[iE]=1000000;sp[iE]=1;spo[iE]=0;sl[iE]=sr[iE]=N-1;for(int k=0;k<mm;k++){SS[(size_t)k*N+iE]=S[(size_t)p[a+k]*n+p[b]];RR[(size_t)k*N+iE]=R[(size_t)p[a+k]*n+p[b]];}}
   long long L0s=L0;for(int k=0;k<a;k++)L0s+=o[p[k]];
   // sub cost of the current arrangement
   long long cs=0;{long long ctx=L0s;if(hs)cs+=ctx;for(int k=0;k<mm;k++){cs+=sp[k]*ctx+spo[k]*so[k];ctx+=so[k];}if(he)cs+=ctx;}
   fbCostOff=cur.c-cs;
   FBIn I{N,L0s,B,Q,so.data(),sp.data(),spo.data(),SS.data(),RR.data(),&spr,sl.data(),sr.data()};
   // Gest: fb uses alpha=1/(Q+Gest) and the sub-instance only sees its own links, so pass the global G
   vector<int> ord=fastBeam(I,W,min(N,128),min(N,128),0,1.0,cur.g,[](){return false;});calls++;
   if((int)ord.size()!=N){fails++;continue;}
   vector<int> q=p;int k2=a;bool ok=true;for(int k=0;k<N;k++){int v=ord[k];if(v==iS&&hs){if(k!=0)ok=false;continue;}if(v==iE&&he){if(k!=N-1)ok=false;continue;}q[k2++]=p[a+v];}
   if(!ok||k2!=b){fails++;continue;}
   Ev z=eval(q);if(z.c>B)continue;
   bool feas=true;{vector<int> ps(n);for(int k=0;k<n;k++)ps[q[k]]=k;for(int k=a;k<b&&feas;k++){int x=q[k];if(k<l[x]||k>r[x])feas=false;for(int u:preds[x])if(ps[u]>=k)feas=false;}}
   if(!feas){fails++;continue;}
   if(obj(z)>obj(cur)+1e-12){p=q;cur=z;wins++;winsP++;}
  }
  fprintf(stderr,"pass %d: wins %d obj %.6f (+%.4f%%) t=%.2fs\n",pass,winsP,obj(cur),100*(obj(cur)-start),double(clock()-t0)/CLOCKS_PER_SEC);
  if(!winsP&&pass>=1)break;}
 fbCostOff=0;
 fprintf(stderr,"calls %d wins %d fails %d  obj %.6f -> %.6f (+%.4f%%) score %.4f\n",calls,wins,fails,start,obj(cur),100*(obj(cur)-start),100*(Q+cur.g)/(Q+100.0*(n-1))*exp(-(double)cur.c/(double)B-.002*cur.e));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
