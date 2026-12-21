#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <array>
#include <cstdlib>
using namespace std;
constexpr int F=26;
using X=array<double,F>;
struct Sample{bool chosen;X f;double s;};
struct Choice{int id;vector<Sample> a;};
vector<Choice> observations[2];
const char* names[]={"link","steer","cost","bestIn","bid","conflict","quota","temporal","bestOut","outGap","nextLost","nextAdjusted","nextRaw","nextCount","released","children","urgent","expected","age","late","survival","right","left","inDepth","deadline","release"};
void fit(int family,int n){
 auto&d=observations[family];X beta{};beta[0]=.11;beta[2]=.13;
 for(int it=0;it<12;it++){
  X grad{};double mat[F][F+1]={};
  double ll[2]={},hit[2]={},sz[2]={};
  for(auto &c:d){
   int test=family?(c.id<=25):(c.id%3==0);
   double maxv=-1e30,total=0;X mean{};
   for(auto&z:c.a){
    double v=0;for(int i=0;i<n;i++)v+=beta[i]*z.f[i];
    maxv=max(maxv,z.s=v);
   }
   for(auto&z:c.a){if(z.chosen){ll[test]+=z.s-maxv;hit[test]+=(z.s==maxv);}total+=z.s=exp(z.s-maxv);}
   ll[test]-=log(total);sz[test]++;
   if(test||it==11)continue;
   for(auto&z:c.a){
    double p=z.s/total;
    for(int i=0;i<n;i++){
     double t=z.f[i];mean[i]+=p*t;grad[i]+=(z.chosen-p)*t;
     for(int j=0;j<=i;j++)mat[i][j]+=p*t*z.f[j];
    }
   }
   for(int i=0;i<n;i++)for(int j=0;j<=i;j++)mat[i][j]-=mean[i]*mean[j];
  }
  if(it==11){
   printf("%s: %d variables. Train %.0f LL %.5f top1 %.3f. Hold %.0f LL %.5f top1 %.3f\n",family?"sparse":"dense",n,sz[0],ll[0]/sz[0],hit[0]/sz[0],sz[1],ll[1]/sz[1],hit[1]/sz[1]);
   for(int i=0;i<n;i++)printf("%s %.3f%s",names[i],i?beta[i]/beta[0]:beta[0],i==n-1?"\n":"  ");
   break;
  }
  for(int i=0;i<n;i++){
   double reg=20;
   mat[i][i]+=reg;mat[i][n]=grad[i]-reg*beta[i];
   for(int j=0;j<i;j++)mat[j][i]=mat[i][j];
  }
  for(int i=0;i<n;i++){
   double u=mat[i][i];for(int j=i;j<=n;j++)mat[i][j]/=u;
   for(int k=0;k<n;k++)if(k!=i){double z=mat[k][i];for(int j=i;j<=n;j++)mat[k][j]-=z*mat[i][j];}
  }
  for(int i=0;i<n;i++)beta[i]+=.8*mat[i][n];
 }
}
int main(){
 for(int id=1;id<=41;id++){
  char path[100];snprintf(path,sizeof path,"contour/traces/%d.dat",id);FILE*f=fopen(path,"r");if(!f)continue;
  int k,b,fam,last=-1;
  while(fscanf(f,"%d%d%d",&k,&b,&fam)==3){
   Sample z{};z.chosen=b;
   for(double&q:z.f)if(fscanf(f,"%lf",&q)!=1)return 2;
   if(last!=k)observations[fam].push_back({id,{}});
   last=k;
   z.s=z.f[0]+z.f[1]+1.3*z.f[2]+.5*(z.f[3]+z.f[4]+z.f[5])+z.f[6];
   observations[fam].back().a.push_back(z);
  }
  fclose(f);
 }
 for(int family:{0,1}){
  for(auto&c:observations[family]){
   double best=-1e30;int count=0;
   for(auto&z:c.a){best=max(best,z.s);count+=z.chosen;}
   if(count!=1)return 3;
   c.a.erase(remove_if(c.a.begin(),c.a.end(),[&](auto &v){return !v.chosen&&v.s<best-(family?85:50);}),c.a.end());
  }
  for(int d:{7,14,26})fit(family,d);
 }
}
