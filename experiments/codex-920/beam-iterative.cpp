// fb.cpp: standalone driver for fb.h.  env: FB_W (4000) FB_D1 (32) FB_D2 (=D1) FB_K (0) FB_LAM (1) FB_GF (0.9: Gest = GF*100*(n-1))
#include <cstdio>
#include <string>
#include <cstdlib>
#include <ctime>
#define FBX 1
#include "fb-iterative.h"
using namespace std;
static int gc(){static char b[1<<16];static size_t p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=(double)v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
int main(){
 fbMandatory=envd("FB_MANDATORY",0)>0;fbAuctionIterations=(int)envd("FB_AUCTION_ITER",1);fbDag=envd("FB_DAG",0)>0;fbAuction=envd("FB_AUCTION",0);fbHT=envd("FB_HT",0);fbHK=(int)envd("FB_HK",12);fbHB=(int)envd("FB_HB",128);fbHM=(int)envd("FB_HM",0);fbHR=envd("FB_HR",0);fbHG=envd("FB_HG",0);fbHS=envd("FB_HS",0);fbLT=envd("FB_LT",0);fbDK=envd("FB_DK",1);fbFC=(int)envd("FB_FC",0);fbFM=(int)envd("FB_FM",1);fbFP=(int)envd("FB_FP",4);
 if(getenv("FB_PC"))fbPC=atoi(getenv("FB_PC"));if(getenv("FB_LC"))fbLC=atoi(getenv("FB_LC"));
 int n=(int)num();long long L0=(long long)num(),B=(long long)num();
 vector<long long> o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){Q+=num();o[i]=(long long)num();pin[i]=(long long)num();pout[i]=(long long)num();}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)x=num();for(auto&x:R)x=num();
 int m=(int)num();vector<vector<int>> in(n),out(n);for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;out[u].push_back(v);in[v].push_back(u);}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}
 {vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
  for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);}
 const bool REV=envd("FB_REV",0)>0;vector<long long> zero(n,0);vector<double> ST,RT;vector<int> lr(n),rr2(n);
 if(REV){ST.resize((size_t)n*n);RT.resize((size_t)n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){ST[(size_t)a*n+b]=S[(size_t)b*n+a];RT[(size_t)a*n+b]=R[(size_t)b*n+a];}
  for(int i=0;i<n;i++){lr[i]=n-1-r[i];rr2[i]=n-1-l[i];}long long off=0;for(int i=0;i<n;i++)off+=pin[i]*L0+pout[i]*o[i];fbCostOff=off;}
 FBIn I=REV?FBIn{n,0,B,Q,pin.data(),o.data(),zero.data(),ST.data(),RT.data(),&out,lr.data(),rr2.data()}:FBIn{n,L0,B,Q,o.data(),pin.data(),pout.data(),S.data(),R.data(),&in,l.data(),r.data()};
 int W=(int)envd("FB_W",4000),D1=(int)envd("FB_D1",32),D2=(int)envd("FB_D2",D1),K=(int)envd("FB_K",0);double LAM=envd("FB_LAM",1),GF=envd("FB_GF",.9);
 vector<vector<int>> allow;if(getenv("FB_ALLOW")){string sp=getenv("FB_ALLOW");size_t p0=0;while(p0<sp.size()){size_t p1=sp.find(' ',p0);if(p1==string::npos)p1=sp.size();string fn=sp.substr(p0,p1-p0);p0=p1+1;if(fn.empty())continue;
   FILE*af=fopen(fn.c_str(),"r");if(!af)continue;vector<int> od(n);bool ok=true;for(int i=0;i<n;i++){if(fscanf(af,"%d",&od[i])!=1){ok=false;break;}od[i]--;}fclose(af);if(ok)allow.push_back(od);}
  fbAllow=&allow;fprintf(stderr,"merge mode: %d orders\n",(int)allow.size());}
 FBStat st;clock_t t0=clock();
 vector<int> ord=fastBeam(I,W,D1,D2,K,LAM,GF*100*(n-1),[](){return false;},&st,(int)envd("FB_DUAL",0),envd("FB_DBAND",0),envd("FB_DMIX",1));
 {int iters=(int)envd("FB_ITER",0);double theta=envd("FB_THETA",1);int pm=(int)envd("FB_PMODE",3);int W2=(int)envd("FB_W2",W);
  auto val=[&](const vector<int>&p){long long ctx=L0,c=0;double g=0,e=0;for(int k=0;k<n;k++){int a=p[k];c+=pin[a]*ctx+pout[a]*o[a];ctx+=o[a];if(k+1<n){g+=S[(size_t)a*n+p[k+1]];e+=R[(size_t)a*n+p[k+1]];}}return c>B?-1e9:log(Q+g)-(double)c/B-.002*e;};
  vector<int> ref=ord;double best=ord.empty()?-1e9:val(ord);
  for(int it=0;it<iters&&!ref.empty();it++){vector<double> pi,pr;fbPotentials(I,ref,GF*100*(n-1),theta,pi,pr);
   vector<int> o2=fastBeam(I,W2,D1,D2,K,LAM,GF*100*(n-1),[](){return false;},nullptr,0,0,1,(pm&1)?pi.data():nullptr,(pm&2)?pr.data():nullptr);
   if(o2.empty())break;double v=val(o2);fprintf(stderr,"iter %d: %.5f -> %.5f\n",it,best,v);if((int)envd("FB_CHAIN",1))ref=o2;if(v>best){best=v;ord=o2;if(!(int)envd("FB_CHAIN",1))ref=o2;}}}
 if(REV)reverse(ord.begin(),ord.end());
 double sec=double(clock()-t0)/CLOCKS_PER_SEC;
 if(ord.empty()){fprintf(stderr,"{\"fb\":0,\"sec\":%.3f}\n",sec);return 2;}
 fprintf(stderr,"{\"fb\":1,\"sec\":%.3f,\"props\":%lld,\"dead\":%d,\"obj\":%.6f}\n",sec,st.props,st.dead,st.bestObj);
 for(int k=0;k<n;k++)printf("%d%c",ord[k]+1,k+1==n?'\n':' ');
}
