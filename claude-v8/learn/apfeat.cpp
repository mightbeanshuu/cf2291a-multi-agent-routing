// apfeat INSTANCE DUMP > out : per ST line, assignment bound of the remaining path {last}+U -> U+{END} under W=alpha*S-.002R
// prints: apW apInBest  (apW = max sum W of a cycle-cover relaxation)
#include <bits/stdc++.h>
#include <fstream>
#include <sstream>
using namespace std;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r");int n;long long L,B;fscanf(f,"%d %lld %lld",&n,&L,&B);vector<double>Qv(n);double Q=0;
  for(int i=0;i<n;i++){double q,o,a,b;fscanf(f,"%lf %lf %lf %lf",&q,&o,&a,&b);Q+=q;}
  vector<double>S((size_t)n*n),R((size_t)n*n);for(auto&x:S)fscanf(f,"%lf",&x);for(auto&x:R)fscanf(f,"%lf",&x);fclose(f);
  ifstream in(argv[2]);string line;double Gest=0;
  while(getline(in,line)){
    if(line.rfind("RUN",0)==0){istringstream is(line);string k,v;is>>k;while(is>>k>>v)if(k=="Gest")Gest=atof(v.c_str());continue;}
    if(line.rfind("ST",0)!=0)continue;
    size_t p=line.find(" P ");istringstream is(line.substr(p+3));vector<int> pre;int x;while(is>>x)pre.push_back(x);
    const double alpha=1.0/max(1.0,Q+Gest);
    vector<char> P(n,0);for(int y:pre)P[y]=1;int last=pre.back();vector<int> U;for(int i=0;i<n;i++)if(!P[i])U.push_back(i);
    int m=U.size();int N=m+1;// rows: 0=last, 1..m = U ; cols: 0..m-1 = U, m = END
    vector<double> C((size_t)N*N);
    for(int r=0;r<N;r++){int a=r==0?last:U[r-1];for(int c=0;c<N;c++){double v;if(c==m)v=0;else{int b=U[c];v=(a==b)?-1e3:alpha*S[(size_t)a*n+b]-.002*R[(size_t)a*n+b];}C[(size_t)r*N+c]=-v;}}
    // hungarian (min), 1-indexed
    vector<double> u(N+1,0),v(N+1,0);vector<int> pp(N+1,0),way(N+1,0);
    for(int i=1;i<=N;i++){pp[0]=i;int j0=0;vector<double> mv(N+1,1e18);vector<char> us(N+1,0);
      do{us[j0]=1;int i0=pp[j0],j1=0;double d=1e18;const double*cr=C.data()+(size_t)(i0-1)*N;
        for(int j=1;j<=N;j++)if(!us[j]){double cu=cr[j-1]-u[i0]-v[j];if(cu<mv[j]){mv[j]=cu;way[j]=j0;}if(mv[j]<d){d=mv[j];j1=j;}}
        for(int j=0;j<=N;j++)if(us[j]){u[pp[j]]+=d;v[j]-=d;}else mv[j]-=d;j0=j1;}while(pp[j0]!=0);
      do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
    double tot=0;int cyc=0;vector<int> succ(N);for(int j=1;j<=N;j++){tot+=C[(size_t)(pp[j]-1)*N+j-1];succ[pp[j]-1]=j-1;}
    // count cycles: map col index c (U[c]) -> row c+1 ; END col m -> row 0 (path closes)
    vector<char> seen(N,0);for(int r=0;r<N;r++)if(!seen[r]){cyc++;int x=r;while(!seen[x]){seen[x]=1;int c=succ[x];x=(c==m)?0:c+1;}}
    printf("%.9f %d\n",-tot,cyc);
  }
}
