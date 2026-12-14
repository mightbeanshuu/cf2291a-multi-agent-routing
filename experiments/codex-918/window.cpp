#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include "../codex-915/beam-marginal.h"
using namespace std;
double setting(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;long long L,B;cin>>n>>L>>B;vector<long long>o(n),pi(n),po(n);double Q=0;for(int x=0;x<n;x++){double q;cin>>q>>o[x]>>pi[x]>>po[x];Q+=q;}
vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;vector<vector<int>>in(n),out(n);for(int i=0;i<m;i++){int u,v;cin>>u>>v;in[--v].push_back(--u);out[u].push_back(v);}
vector<int>l(n),r(n);for(int i=0;i<n;i++){cin>>l[i]>>r[i];--l[i];--r[i];}
vector<int>p(n);FILE*f=fopen(getenv("DB_REF"),"r");if(!f)return 3;for(int&i:p){if(fscanf(f,"%d",&i)!=1)return 4;--i;}fclose(f);
auto eval=[&](const vector<int>&a,long long*cp=nullptr,double*gp=nullptr){long long ctx=L,c=0;double g=0,e=0;for(int k=0;k<n;k++){int x=a[k];c+=pi[x]*ctx+po[x]*o[x];ctx+=o[x];if(k){g+=S[a[k-1]*n+x];e+=R[a[k-1]*n+x];}}if(cp)*cp=c;if(gp)*gp=g;return c>B?-1e100:log(max(1e-100,Q+g))-double(c)/B-.002*e;};
long long fullC;double fullG,best=eval(p,&fullC,&fullG);int attempts=0,accepted=0,dead=0;double initial=best;
fbHT=setting("DB_HT",.5);fbHB=setting("DB_BAND",96);fbHG=.6;fbHM=4;fbAuction=1;
int width=setting("DB_WIDTH",300),size=setting("DB_SIZE",64);mt19937 rng(setting("DB_SEED",2291));clock_t start=clock();double limit=setting("DB_SECONDS",2);
auto elapsed=[&](){return double(clock()-start)/CLOCKS_PER_SEC;};
while(elapsed()<limit){int len=min(n,size),first=rng()%(n-len+1),z=len+2;vector<int>nodes(p.begin()+first,p.begin()+first+len),idx(n,-1);for(int i=0;i<len;i++)idx[nodes[i]]=i+1;
vector<long long>oo(z),pp(z),qq(z);vector<int>ll(z),rr(z);vector<vector<int>>pred(z);vector<double>ss(z*z),risk(z*z);
long long localL=L;for(int k=0;k<first;k++)localL+=o[p[k]];long long localC=0,ctx=localL;
for(int i=0;i<len;i++){int x=nodes[i],j=i+1;oo[j]=o[x];pp[j]=pi[x];qq[j]=po[x];ll[j]=max(1,l[x]-first+1);rr[j]=min(len,r[x]-first+1);for(int u:in[x])if(idx[u]>=0)pred[j].push_back(idx[u]);localC+=pi[x]*ctx+po[x]*o[x];ctx+=o[x];}
pp[0]=1;oo[z-1]=1;ll[0]=rr[0]=0;ll[z-1]=rr[z-1]=z-1;
for(int i=1;i<=len;i++){int x=nodes[i-1];for(int j=1;j<=len;j++){int y=nodes[j-1];ss[i*z+j]=S[x*n+y];risk[i*z+j]=R[x*n+y];}if(first){int a=p[first-1];ss[i]=S[a*n+x];risk[i]=R[a*n+x];}if(first+len<n){int b=p[first+len];ss[i*z+z-1]=S[x*n+b];risk[i*z+z-1]=R[x*n+b];}}
double localG=0;for(int k=0;k<z-1;k++)localG+=ss[k*z+k+1];fbCostOff=fullC-localC-localL;
FBIn I{z,localL,B,Q+fullG-localG,oo.data(),pp.data(),qq.data(),ss.data(),risk.data(),&pred,ll.data(),rr.data()};
fbKill=limit;fbClock=elapsed;auto a=fastBeam(I,width,128,128,0,1,localG,[&](){return elapsed()>=limit;});attempts++;if(a.empty()){dead++;continue;}if(a[0]!=0||a.back()!=z-1)return 5;
vector<int>cand=p;for(int j=0;j<len;j++)cand[first+j]=nodes[a[j+1]-1];double score=eval(cand);if(score>best+1e-12){best=score;p.swap(cand);accepted++;eval(p,&fullC,&fullG);}
}
for(int i=0;i<n;i++)cout<<p[i]+1<<(i+1==n?'\n':' ');fprintf(stderr,"{\"seconds\":%.6f,\"attempts\":%d,\"accepted\":%d,\"dead\":%d,\"gain_log\":%.9f}\n",elapsed(),attempts,accepted,dead,best-initial);
}
