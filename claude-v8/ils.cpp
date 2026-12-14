// ils.cpp: iterated local search on a given order. kick = forced guided segment move, then best-improvement descent around the touched positions; keep if better.
// usage: ils INSTANCE ORDER [SEC=10] [RANGE=80] [K=8] [SEED=1]
#include <bits/stdc++.h>
#include <random>
using namespace std;
int n;double L0,B,Q;vector<double> o,pin,pout,S,R;vector<int> l,r,p;vector<double> PO,PP;double G,E,C;vector<vector<int>> succ;vector<vector<char>> mustB; bool anyPred=false;
static inline double sv(int a,int b){return a<0||b<0?0:S[(size_t)a*n+b];}
static inline double rv(int a,int b){return a<0||b<0?0:R[(size_t)a*n+b];}
void rebuild(int a,int b){ // prefix sums for positions a..b (inclusive), PO[k]=sum o of positions <k
 for(int k=a;k<=b&&k<n;k++){PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];}}
void full(){G=E=0;C=0;PO[0]=PP[0]=0;for(int k=0;k<n;k++){C+=pin[p[k]]*(L0+PO[k])+pout[p[k]]*o[p[k]];PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];if(k){G+=sv(p[k-1],p[k]);E+=rv(p[k-1],p[k]);}}}
// exchange adjacent blocks X=[a,b) and Y=[b,c)  ->  Y X.  returns delta objective (or -1e9 if infeasible); fills dG,dE,dC
static inline double evalX(int a,int b,int c,double&dG,double&dE,double&dC,bool checkFeas){
 const int x0=a?p[a-1]:-1,X1=p[a],X2=p[b-1],Y1=p[b],Y2=p[c-1],y0=c<n?p[c]:-1;
 dG=sv(x0,Y1)+sv(Y2,X1)+sv(X2,y0)-sv(x0,X1)-sv(X2,Y1)-sv(Y2,y0);
 dE=rv(x0,Y1)+rv(Y2,X1)+rv(X2,y0)-rv(x0,X1)-rv(X2,Y1)-rv(Y2,y0);
 const double OX=PO[b]-PO[a],PX=PP[b]-PP[a],OY=PO[c]-PO[b],PY=PP[c]-PP[b];
 dC=OY*PX-OX*PY;
 if(C+dC>B)return -1e9;
 if(checkFeas){const int lx=b-a,ly=c-b;for(int k=a;k<b;k++)if(k+ly>r[p[k]])return -1e9;for(int k=b;k<c;k++)if(k-lx<l[p[k]])return -1e9;
  if(anyPred)for(int k=a;k<b;k++){const vector<char>&mb=mustB[p[k]];for(int q=b;q<c;q++)if(mb[p[q]])return -1e9;}}
 return log((Q+G+dG)/(Q+G))-dC/B-.002*dE;}
static inline void applyX(int a,int b,int c,double dG,double dE,double dC){rotate(p.begin()+a,p.begin()+b,p.begin()+c);rebuild(a,c-1);G+=dG;E+=dE;C+=dC;}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");fscanf(f,"%d %lf %lf",&n,&L0,&B);o.resize(n);pin.resize(n);pout.resize(n);Q=0;for(int i=0;i<n;i++){double q;fscanf(f,"%lf %lf %lf %lf",&q,&o[i],&pin[i],&pout[i]);Q+=q;}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)fscanf(f,"%lf",&x);for(auto&x:R)fscanf(f,"%lf",&x);
 int m;fscanf(f,"%d",&m);succ.assign(n,{});for(int i=0;i<m;i++){int a,b;fscanf(f,"%d %d",&a,&b);succ[a-1].push_back(b-1);}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 if(m){anyPred=true;mustB.assign(n,vector<char>(n,0));for(int a=0;a<n;a++)for(int b:succ[a])mustB[a][b]=1;} // direct edges only (sufficient: adjacent-block exchange keeps other pairs' order)
 p.resize(n);f=fopen(argv[2],"r");for(int i=0;i<n;i++){fscanf(f,"%d",&p[i]);p[i]--;}fclose(f);
 const double SEC=argc>3?atof(argv[3]):10;const int RANGE=argc>4?atoi(argv[4]):80,K=argc>5?atoi(argv[5]):8;mt19937_64 rng(argc>6?atoi(argv[6]):1);
 PO.assign(n+1,0);PP.assign(n+1,0);full();auto obj=[&](){return log(Q+G)-C/B-.002*E;};const double start=obj();
 // candidate lists by link weight
 const double al=1/(Q+G);vector<int> inL((size_t)n*K),outL((size_t)n*K);{vector<int> id(n);for(int x=0;x<n;x++){
   iota(id.begin(),id.end(),0);partial_sort(id.begin(),id.begin()+K+1,id.end(),[&](int a,int b){return al*S[(size_t)a*n+x]-.002*R[(size_t)a*n+x]>al*S[(size_t)b*n+x]-.002*R[(size_t)b*n+x];});int c=0;for(int i=0;i<=K&&c<K;i++)if(id[i]!=x)inL[(size_t)x*K+c++]=id[i];
   iota(id.begin(),id.end(),0);partial_sort(id.begin(),id.begin()+K+1,id.end(),[&](int a,int b){return al*S[(size_t)x*n+a]-.002*R[(size_t)x*n+a]>al*S[(size_t)x*n+b]-.002*R[(size_t)x*n+b];});c=0;for(int i=0;i<=K&&c<K;i++)if(id[i]!=x)outL[(size_t)x*K+c++]=id[i];}}
 vector<int> pos(n);auto setpos=[&](int a,int b){for(int k=a;k<=b;k++)pos[p[k]]=k;};setpos(0,n-1);
 // move segment [i,i+len) so that it ends up starting right after agent at position j (j<i-1 or j>=i+len). expressed as adjacent block exchange.
 auto blocks=[&](int i,int len,int j,int&a,int&b,int&c){if(j>=i+len){a=i;b=i+len;c=j+1;}else{a=j+1;b=i;c=i+len;}};
 clock_t t0=clock();long long kicks=0,wins=0,evals=0;vector<int> dirty,save;vector<char> isD(n,0);
 auto descent=[&](int&lo,int&hi){ // best-improvement moves for segments starting at dirty positions; lo/hi = touched range
  for(int step=0;step<12;step++){double best=1e-12;int ba=-1,bb=0,bc=0;double bG=0,bE=0,bC=0;
   for(int d:dirty){ if(d<0||d>=n)continue;
    for(int len=1;len<=3&&d+len<=n;len++){const int i=d;
     for(int j=max(-1,i-RANGE);j<min(n,i+len+RANGE);j++){if(j>=i-1&&j<i+len)continue;int a,b,c;blocks(i,len,j,a,b,c);double dG,dE,dC;evals++;
      double dl=evalX(a,b,c,dG,dE,dC,false);if(dl>best){dl=evalX(a,b,c,dG,dE,dC,true);if(dl>best){best=dl;ba=a;bb=b;bc=c;bG=dG;bE=dE;bC=dC;}}}}}
   if(ba<0)break;applyX(ba,bb,bc,bG,bE,bC);lo=min(lo,ba);hi=max(hi,bc-1);
   dirty.clear();for(int k:{ba-2,ba-1,ba,ba+1,ba+(bc-bb)-2,ba+(bc-bb)-1,ba+(bc-bb),ba+(bc-bb)+1,bc-3,bc-2,bc-1,bc})if(k>=0&&k<n)dirty.push_back(k);
   sort(dirty.begin(),dirty.end());dirty.erase(unique(dirty.begin(),dirty.end()),dirty.end());}};
 while(double(clock()-t0)/CLOCKS_PER_SEC<SEC){
  kicks++;const int len=1+(int)(rng()%3);const int i=(int)(rng()%(n-len+1));const int v1=p[i],v2=p[i+len-1];int j=-2;
  if(rng()&1){const int c=inL[(size_t)v1*K+rng()%K];j=pos[c];}else{const int d=outL[(size_t)v2*K+rng()%K];j=pos[d]-1;}
  if(j>=i-1&&j<i+len)continue;if(abs(j-i)>RANGE)continue;if(j<-1||j>=n)continue;
  int a,b,c;blocks(i,len,j,a,b,c);double dG,dE,dC;const double dl=evalX(a,b,c,dG,dE,dC,true);if(dl<-1e8)continue;
  const double before=obj();const double G0=G,E0=E,C0=C;int lo=a,hi=c-1;
  const int slo=max(0,a-RANGE-4),shi=min(n-1,c+RANGE+4);save.assign(p.begin()+slo,p.begin()+shi+1);
  applyX(a,b,c,dG,dE,dC);
  dirty.clear();for(int k:{a-2,a-1,a,a+1,a+(c-b)-2,a+(c-b)-1,a+(c-b),a+(c-b)+1,c-3,c-2,c-1,c})if(k>=0&&k<n)dirty.push_back(k);
  sort(dirty.begin(),dirty.end());dirty.erase(unique(dirty.begin(),dirty.end()),dirty.end());
  descent(lo,hi);
  if(obj()>before+1e-11&&lo>=slo&&hi<=shi){wins++;setpos(lo,hi);if(wins<=20)fprintf(stderr,"win %lld at kick %lld: +%.6f\n",wins,kicks,obj()-before);}
  else{if(lo<slo||hi>shi){ // touched outside the snapshot: recompute everything from a full restore is impossible -> keep only if better
    if(obj()>before+1e-11){wins++;setpos(0,n-1);continue;}
    fprintf(stderr,"range overflow, abort\n");break;}
   copy(save.begin(),save.end(),p.begin()+slo);G=G0;E=E0;C=C0;rebuild(slo,shi);}
 }
 full();fprintf(stderr,"kicks %lld wins %lld evals %lld  obj %.6f -> %.6f (+%.4f%%) score %.4f\n",kicks,wins,evals,start,obj(),100*(obj()-start),100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B-.002*E));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
