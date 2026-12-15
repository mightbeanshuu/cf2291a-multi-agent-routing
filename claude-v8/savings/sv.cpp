// savings construction: greedily merge chains of strong links; chains ordered as Smith blocks (sumO/sumP ascending).
// usage: sv IN [Kcand=20] [jfac=1.0] > order   (ignores windows; precedence must be absent)
#include <bits/stdc++.h>
#include <fstream>
using namespace std;
typedef long long ll;typedef __int128 LL;
int n;ll L0,B;vector<ll>Qv,O,P,PO;vector<vector<double>>S,R;
struct Ev{double qg,c,e,score;};
Ev evalo(const vector<int>&o){double G=0,E=0;LL C=0;LL pre=L0;double Q=0;for(int i=0;i<n;i++)Q+=Qv[i];
 for(int k=0;k<n;k++){int a=o[k];C+=(LL)P[a]*pre+(LL)PO[a]*O[a];pre+=O[a];if(k+1<n){G+=S[a][o[k+1]];E+=R[a][o[k+1]];}}
 double U=Q+100.0*(n-1);double sc=100*(Q+G)/U*exp(-(double)C/B)*exp(-.002*E);return {Q+G,(double)C/B,E,sc};}
int main(int argc,char**argv){ifstream f(argv[1]);int K=argc>2?atoi(argv[2]):20;double jf=argc>3?atof(argv[3]):1.0;
 f>>n>>L0>>B;Qv.resize(n);O.resize(n);P.resize(n);PO.resize(n);vector<double>qd(n);
 for(int i=0;i<n;i++){double q;f>>q>>O[i]>>P[i]>>PO[i];Qv[i]=0;qd[i]=q;}
 S.assign(n,vector<double>(n));R.assign(n,vector<double>(n));for(auto&r:S)for(auto&x:r)f>>x;for(auto&r:R)for(auto&x:r)f>>x;
 double Q=0;for(double q:qd)Q+=q;
 // Smith order + baseline
 vector<int>sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){LL x=(LL)O[a]*P[b],y=(LL)O[b]*P[a];return x!=y?x<y:a<b;});
 auto full=[&](const vector<int>&o){double G=0,E=0;LL C=0;LL pre=L0;for(int k=0;k<n;k++){int a=o[k];C+=(LL)P[a]*pre+(LL)PO[a]*O[a];pre+=O[a];if(k+1<n){G+=S[a][o[k+1]];E+=R[a][o[k+1]];}}
  double U=Q+100.0*(n-1);return 100*(Q+G)/U*exp(-(double)C/B)*exp(-.002*E);};
 double mS=0,mR=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){mS+=S[a][b];mR+=R[a][b];}mS/=double(n)*(n-1);mR/=double(n)*(n-1);
 double Gest=getenv("GEST")?atof(getenv("GEST"))*(n-1):.87*100*(n-1);double al=1.0/(Q+Gest);
 // chains
 vector<int>cid(n),nx(n,-1),pv(n,-1);vector<LL>cO(n),cP(n);vector<int>hd(n),tl(n);vector<char>alive(n,1);
 for(int i=0;i<n;i++){cid[i]=i;cO[i]=O[i];cP[i]=P[i];hd[i]=tl[i]=i;}
 // candidate links: top-K by alpha*S - .002R per agent
 vector<vector<int>>cand(n);for(int a=0;a<n;a++){vector<pair<double,int>>v;for(int b=0;b<n;b++)if(b!=a)v.push_back({al*S[a][b]-.002*R[a][b],b});partial_sort(v.begin(),v.begin()+K,v.end(),greater<>());for(int j=0;j<K;j++)cand[a].push_back(v[j].second);}
 double jv=jf*(al*mS-.002*mR);
 int merges=0;
 while(true){
  // block list sorted by ratio
  vector<int>bl;for(int c=0;c<n;c++)if(alive[c])bl.push_back(c);
  sort(bl.begin(),bl.end(),[&](int a,int b){LL x=cO[a]*cP[b],y=cO[b]*cP[a];return x!=y?x<y:a<b;});
  int m=bl.size();vector<int>pos(n,-1);for(int i=0;i<m;i++)pos[bl[i]]=i;
  vector<LL>pO(m+1,0),pP(m+1,0);for(int i=0;i<m;i++){pO[i+1]=pO[i]+cO[bl[i]];pP[i+1]=pP[i]+cP[bl[i]];}
  double best=0;int ba=-1,bb=-1;
  for(int a=0;a<n;a++){if(nx[a]!=-1)continue;int A=cid[a];
   for(int b:cand[a]){if(pv[b]!=-1)continue;int Bc=cid[b];if(Bc==A)continue;
    // old pair costs
    int ia=pos[A],ib=pos[Bc];
    auto pairsOf=[&](int c,int i,int ex,int iex)->LL{ // c at index i, others excluding ex
      LL sOb=pO[i],sPa=pP[m]-pP[i+1];if(iex<i)sOb-=cO[ex];else sPa-=cP[ex];return cO[c]*sPa+cP[c]*sOb;};
    LL oldc=pairsOf(A,ia,Bc,ib)+pairsOf(Bc,ib,A,ia)+(ia<ib?cO[A]*cP[Bc]:cO[Bc]*cP[A]);
    LL nO=cO[A]+cO[Bc],nP=cP[A]+cP[Bc];
    // insertion index q among others (excluding A,B): first index i with ratio(bl[i]) > nO/nP
    int lo=0,hi=m;while(lo<hi){int md=(lo+hi)/2;int c=bl[md];if(cO[c]*nP<=nO*cP[c])lo=md+1;else hi=md;}
    LL sOb=pO[lo],sPa=pP[m]-pP[lo];if(ia<lo)sOb-=cO[A];else sPa-=cP[A];if(ib<lo)sOb-=cO[Bc];else sPa-=cP[Bc];
    LL newc=nO*sPa+nP*sOb+cO[A]*cP[Bc];
    double d=al*S[a][b]-.002*R[a][b]-jv-(double)(newc-oldc)/B;
    if(d>best){best=d;ba=a;bb=b;}}}
  if(ba<0)break;
  int A=cid[ba],Bc=cid[bb];nx[ba]=bb;pv[bb]=ba;for(int x=hd[Bc];x!=-1;x=nx[x])cid[x]=A;tl[A]=tl[Bc];cO[A]+=cO[Bc];cP[A]+=cP[Bc];alive[Bc]=0;merges++;}
 vector<int>bl;for(int c=0;c<n;c++)if(alive[c])bl.push_back(c);
 sort(bl.begin(),bl.end(),[&](int a,int b){LL x=cO[a]*cP[b],y=cO[b]*cP[a];return x!=y?x<y:a<b;});
 vector<int>o;for(int c:bl)for(int x=hd[c];x!=-1;x=nx[x])o.push_back(x);
 Ev e=evalo(o);(void)e;
 double G=0,E=0;for(int k=0;k+1<n;k++){G+=S[o[k]][o[k+1]];E+=R[o[k]][o[k+1]];}
 fprintf(stderr,"merges %d chains %zu avgS %.2f R/e %.3f smith %.4f score %.4f\n",merges,bl.size(),G/(n-1),E/(n-1),full(sm),full(o));
 for(int k=0;k<n;k++)printf("%d%c",o[k]+1,k+1==n?'\n':' ');}
