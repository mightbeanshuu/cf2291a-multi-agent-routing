#pragma once
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Inst{
  int n; ll L0,B; double Q=0; vector<ll> o,pin,pout; vector<float> S,R; int m; vector<vector<int>> out,in; vector<int> l,r;
  vector<int> rk, so; // smith rank, smith order
  float s(int a,int b)const{return S[(size_t)a*n+b];} float rr(int a,int b)const{return R[(size_t)a*n+b];}
};
static Inst readInst(FILE*f){
  Inst I; static char buf[1<<16]; size_t len=0,pos=0;
  auto gc=[&]()->int{if(pos==len){len=fread(buf,1,sizeof buf,f);pos=0;if(!len)return -1;}return buf[pos++];};
  auto num=[&]()->double{int c=gc();while(c!=-1&&!(isdigit(c)||c=='.'||c=='-'))c=gc();double v=0;bool neg=false;if(c=='-'){neg=true;c=gc();}while(c!=-1&&isdigit(c)){v=v*10+(c-'0');c=gc();}if(c=='.'){double sc=.1;c=gc();while(c!=-1&&isdigit(c)){v+=sc*(c-'0');sc*=.1;c=gc();}}return neg?-v:v;};
  auto inum=[&]()->ll{int c=gc();while(c!=-1&&!isdigit(c))c=gc();ll v=0;while(c!=-1&&isdigit(c)){v=v*10+(c-'0');c=gc();}return v;};
  I.n=inum();I.L0=inum();I.B=inum();int n=I.n;I.o.resize(n);I.pin.resize(n);I.pout.resize(n);
  for(int i=0;i<n;i++){I.Q+=num();I.o[i]=inum();I.pin[i]=inum();I.pout[i]=inum();}
  I.S.resize((size_t)n*n);I.R.resize((size_t)n*n);
  for(auto&x:I.S)x=(float)num(); for(auto&x:I.R)x=(float)num();
  I.m=inum();I.out.assign(n,{});I.in.assign(n,{});
  for(int k=0;k<I.m;k++){int u=inum()-1,v=inum()-1;I.out[u].push_back(v);I.in[v].push_back(u);}
  I.l.resize(n);I.r.resize(n);for(int i=0;i<n;i++){I.l[i]=inum()-1;I.r[i]=inum()-1;}
  I.so.resize(n);iota(I.so.begin(),I.so.end(),0);
  sort(I.so.begin(),I.so.end(),[&](int a,int b){__int128 x=(__int128)I.o[a]*I.pin[b],y=(__int128)I.o[b]*I.pin[a];return x!=y?x<y:a<b;});
  I.rk.resize(n);for(int i=0;i<n;i++)I.rk[I.so[i]]=i;
  return I;
}
struct Ev{ll c;double g,e;bool ok;};
static Ev evalP(const Inst&I,const vector<int>&p){
  int n=I.n;Ev z{0,0,0,true};ll tok=I.L0;vector<int>ps(n,-1);
  for(int k=0;k<n;k++){int u=p[k];ps[u]=k;z.c+=I.pin[u]*tok+I.pout[u]*I.o[u];tok+=I.o[u];if(k){z.g+=I.s(p[k-1],u);z.e+=I.rr(p[k-1],u);}if(k<I.l[u]||k>I.r[u])z.ok=false;}
  for(int u=0;u<n;u++)for(int v:I.out[u])if(ps[u]>=ps[v])z.ok=false;
  if(z.c>I.B)z.ok=false;return z;
}
static double objOf(const Inst&I,const Ev&z){return log(max(1e-100,I.Q+z.g))-(double)z.c/I.B-.002*z.e;}
static double pointsOf(const Inst&I,const Ev&z){double U=I.Q+100.0*(I.n-1);if(!z.ok)return 0;return 100*(I.Q+z.g)/U*exp(-(double)z.c/I.B-.002*z.e);}
static vector<int> readOrder(const char*fn,int n){vector<int>p;FILE*f=fopen(fn,"r");int x;while(fscanf(f,"%d",&x)==1)p.push_back(x-1);fclose(f);return p;}
// Hungarian for max-weight assignment on dense matrix a (n x n), returns col for each row. cost minimized: pass negative.
static vector<int> hungarianMin(const vector<double>&c,int n){
  vector<double>u(n+1),v(n+1);vector<int>p(n+1),way(n+1);
  for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<double>minv(n+1,1e300);vector<char>used(n+1,0);
    do{used[j0]=1;int i0=p[j0],j1=0;double d=1e300;for(int j=1;j<=n;j++)if(!used[j]){double cur=c[(size_t)(i0-1)*n+j-1]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
      for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
    do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
  vector<int>ans(n);for(int j=1;j<=n;j++)ans[p[j]-1]=j-1;return ans;
}
