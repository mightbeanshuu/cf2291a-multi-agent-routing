#include "fast_cont2_beam.h"
#include <fstream>

int main(int argc,char**argv){
 using namespace std;
 if(argc<5){cerr<<"usage: beam_probe instance reference width temporalMode [period] [seconds]\n";return 1;}
 ifstream f(argv[1]);int n;long long L,B;f>>n>>L>>B;
 vector<long long>o(n),p(n),po(n);double Q=0;
 for(int i=0;i<n;i++){double q;f>>q>>o[i]>>p[i]>>po[i];Q+=q;}
 vector<double>S(n*n),R(n*n);for(auto&x:S)f>>x;for(auto&x:R)f>>x;
 int m;f>>m;vector<vector<int>>pred(n),out(n);
 for(int i=0;i<m;i++){int u,v;f>>u>>v;pred[v-1].push_back(u-1);out[u-1].push_back(v-1);}
 vector<int>l(n),r(n),deg(n),top;
 for(int i=0;i<n;i++){f>>l[i]>>r[i];--l[i];--r[i];deg[i]=pred[i].size();if(!deg[i])top.push_back(i);}
 if(!f){cerr<<"bad instance\n";return 2;}
 for(size_t i=0;i<top.size();i++)for(int v:out[top[i]])if(!--deg[v])top.push_back(v);
 if((int)top.size()!=n)return 3;
 for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);
 for(int j=n-1;j>=0;j--)for(int v:out[top[j]])r[top[j]]=min(r[top[j]],r[v]-1);
 ifstream g(argv[2]);vector<int>ref(n);for(int&i:ref){g>>i;--i;if(i<0||i>=n)return 4;}
 if(!g)return 4;
 double G=0,mean=0,mx=0;
 for(int i=1;i<n;i++)G+=S[ref[i-1]*n+ref[i]];
 for(int i=0;i<n;i++){double z=0;for(int j=0;j<n;j++)if(i!=j){mean+=S[i*n+j];z=max(z,S[i*n+j]);}mx+=z;}
 const bool sparse=mean/(n*(n-1))<.3*mx/n;
 fbHT=.5;fbHB=sparse?128:96;fbHK=12;fbAuction=1;fbAG=8;
 fbHG=sparse?0:.6;fbHM=sparse?0:4;gASR=0;fbCtl=0;
 temporalMode=atoi(argv[4]);temporalPeriod=argc>5?atoi(argv[5]):8;
 const int width=atoi(argv[3]);const double sec=argc>6?atof(argv[6]):0;
 clock_t start=clock();fbClock=[&](){return double(clock()-start)/CLOCKS_PER_SEC;};fbKill=1e9;
 FBIn I{n,L,B,Q,o.data(),p.data(),po.data(),S.data(),R.data(),&pred,l.data(),r.data()};
 
if(sec>0){fbSoft=sec*.94;fbCtl=1;fbW0=min(width,3000);fbKill=sec;}
FBStat stat;
 auto ans=fastBeam(I,width,128,128,0,sparse?1:1.3,G,[&](){return sec>0&&fbClock()>sec*.97;},&stat);
 if((int)ans.size()!=n){cerr<<"no solution\n";return 5;}
 for(int i=0;i<n;i++)cout<<ans[i]+1<<(i+1==n?'\n':' ');
 cerr<<"{\"cpu\":"<<fbClock()<<",\"proposals\":"<<stat.props<<",\"dead\":"<<stat.dead<<",\"mode\":"<<temporalMode<<"}\n";
}
