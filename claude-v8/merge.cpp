// merge.cpp: optimal-merge large-neighbourhood polisher (experiment).
// Split the current order into two subsequences A and B (each keeps its internal order) and find the best
// interleaving by an exact O(|A||B|) DP on the linearised objective  G/(Q+G0) - lam*C/B - 0.002*E.
// usage: merge INSTANCE ORDER seconds [lam=1] [seed=1]   -> prints improved order on stdout, stats on stderr
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
using namespace std;
int n;double L0,Bv;vector<double> q,o,pin,pout;vector<float> S,R;int m;vector<pair<int,int>> pe;vector<int> l,r;double Q=0;
struct Ev{double G,E,C;bool ok;double obj;};
Ev eval(const vector<int>&p){Ev e{0,0,0,true,0};double T=L0;vector<int> pos(n);for(int k=0;k<n;k++){int u=p[k];pos[u]=k;if(k<l[u]||k>r[u])e.ok=false;e.C+=pin[u]*T+pout[u]*o[u];T+=o[u];if(k){e.G+=S[(size_t)p[k-1]*n+u];e.E+=R[(size_t)p[k-1]*n+u];}}
 for(auto&ed:pe)if(pos[ed.first]>pos[ed.second])e.ok=false;if(e.C>Bv)e.ok=false;e.obj=log(Q+e.G)-e.C/Bv-.002*e.E;return e;}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");if(!f)return 1;if(fscanf(f,"%d %lf %lf",&n,&L0,&Bv)!=3)return 1;q.resize(n);o.resize(n);pin.resize(n);pout.resize(n);
 for(int i=0;i<n;i++){if(fscanf(f,"%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i])!=4)return 1;Q+=q[i];}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(size_t i=0;i<(size_t)n*n;i++)if(fscanf(f,"%f",&S[i])!=1)return 1;for(size_t i=0;i<(size_t)n*n;i++)if(fscanf(f,"%f",&R[i])!=1)return 1;
 if(fscanf(f,"%d",&m)!=1)return 1;pe.resize(m);for(auto&e:pe){if(fscanf(f,"%d %d",&e.first,&e.second)!=2)return 1;e.first--;e.second--;}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){if(fscanf(f,"%d %d",&l[i],&r[i])!=2)return 1;l[i]--;r[i]--;}fclose(f);
 vector<int> p(n);{FILE*g=fopen(argv[2],"r");for(int i=0;i<n;i++){if(fscanf(g,"%d",&p[i])!=1)return 1;p[i]--;}fclose(g);}
 double secs=atof(argv[3]);double lam=argc>4?atof(argv[4]):1;unsigned seed=argc>5?atoi(argv[5]):1;mt19937 rng(seed);
 Ev cur=eval(p);double obj0=cur.obj;if(!cur.ok){fprintf(stderr,"input order invalid\n");}
 auto t0=chrono::steady_clock::now();auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 vector<int> A,Bq,idx(n);vector<char> inB(n);vector<double> PA,PB;vector<int> reqA,reqB;
 vector<double> fA,fB;vector<unsigned char> gA,gB;long iters=0,acc=0,infeas=0;const double NEG=-1e300;
 const double fr[6]={.5,.35,.2,.1,.05,.02};
 while(el()<secs){iters++;
  double pf=fr[rng()%6];int blk=1+(rng()%3==0?rng()%8:0);
  A.clear();Bq.clear();
  for(int k=0;k<n;){bool b=(rng()%100000)<pf*100000;for(int t=0;t<blk&&k<n;t++,k++){inB[p[k]]=b;if(b){idx[p[k]]=Bq.size();Bq.push_back(p[k]);}else{idx[p[k]]=A.size();A.push_back(p[k]);}}}
  int a=A.size(),b=Bq.size();if(!a||!b)continue;
  PA.assign(a+1,0);PB.assign(b+1,0);for(int i=0;i<a;i++)PA[i+1]=PA[i]+o[A[i]];for(int j=0;j<b;j++)PB[j+1]=PB[j]+o[Bq[j]];
  reqA.assign(b,0);reqB.assign(a,0);
  for(auto&e:pe){int u=e.first,v=e.second;if(!inB[u]&&inB[v])reqA[idx[v]]=max(reqA[idx[v]],idx[u]+1);else if(inB[u]&&!inB[v])reqB[idx[v]]=max(reqB[idx[v]],idx[u]+1);}
  double alpha=1.0/(Q+cur.G),cw=lam/Bv;size_t W=b+1,N2=(size_t)(a+1)*W;
  fA.assign(N2,NEG);fB.assign(N2,NEG);gA.assign(N2,0);gB.assign(N2,0);
  for(int i=0;i<=a;i++)for(int j=0;j<=b;j++){size_t s=(size_t)i*W+j;double va=fA[s],vb=fB[s];bool start=(i==0&&j==0);if(!start&&va==NEG&&vb==NEG)continue;int pos=i+j;double T=L0+PA[i]+PB[j];
   int la=i?A[i-1]:-1,lb=j?Bq[j-1]:-1;
   if(i<a){int x=A[i];if(pos>=l[x]&&pos<=r[x]&&j>=reqB[i]){double c=cw*pin[x]*T;double best=NEG;unsigned char from=0;
     if(start){best=-c;}else{if(va!=NEG){double v=va+alpha*S[(size_t)la*n+x]-.002*R[(size_t)la*n+x]-c;if(v>best){best=v;from=0;}}if(vb!=NEG){double v=vb+alpha*S[(size_t)lb*n+x]-.002*R[(size_t)lb*n+x]-c;if(v>best){best=v;from=1;}}}
     size_t s2=s+W;if(best>fA[s2]){fA[s2]=best;gA[s2]=from;}}}
   if(j<b){int x=Bq[j];if(pos>=l[x]&&pos<=r[x]&&i>=reqA[j]){double c=cw*pin[x]*T;double best=NEG;unsigned char from=0;
     if(start){best=-c;}else{if(va!=NEG){double v=va+alpha*S[(size_t)la*n+x]-.002*R[(size_t)la*n+x]-c;if(v>best){best=v;from=0;}}if(vb!=NEG){double v=vb+alpha*S[(size_t)lb*n+x]-.002*R[(size_t)lb*n+x]-c;if(v>best){best=v;from=1;}}}
     size_t s2=s+1;if(best>fB[s2]){fB[s2]=best;gB[s2]=from;}}}
  }
  size_t e=(size_t)a*W+b;if(fA[e]==NEG&&fB[e]==NEG)continue;
  vector<int> np(n);int i=a,j=b;int last=fA[e]>=fB[e]?0:1;
  for(int k=n-1;k>=0;k--){size_t s=(size_t)i*W+j;if(last==0){np[k]=A[i-1];int from=gA[s];i--;last=from;}else{np[k]=Bq[j-1];int from=gB[s];j--;last=from;}}
  Ev ne=eval(np);if(!ne.ok){infeas++;continue;}
  if(ne.obj>cur.obj+1e-12){cur=ne;p=np;acc++;}
 }
 fprintf(stderr,"merge: iters %ld acc %ld infeasible %ld  obj %.6f -> %.6f  (%+.4f%%)\n",iters,acc,infeas,obj0,cur.obj,100*(cur.obj-obj0));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
