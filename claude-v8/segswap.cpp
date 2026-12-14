// segswap.cpp: exhaustive local search over non-adjacent segment swaps  A M C -> C M A  (4 links), plus adjacent block exchange (3 links).
// usage: segswap INSTANCE ORDER [Lmax=4] [Mmax=80]  -> prints counts of improving moves, applies best-improvement until none, writes order to stdout
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");int n;double L0,B;fscanf(f,"%d %lf %lf",&n,&L0,&B);
 vector<double> q(n),o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){fscanf(f,"%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)fscanf(f,"%lf",&x);for(auto&x:R)fscanf(f,"%lf",&x);
 int m;fscanf(f,"%d",&m);for(int i=0;i<m;i++){int a,b;fscanf(f,"%d %d",&a,&b);}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 vector<int> p(n);f=fopen(argv[2],"r");for(int i=0;i<n;i++){fscanf(f,"%d",&p[i]);p[i]--;}fclose(f);
 int LM=argc>3?atoi(argv[3]):4,MM=argc>4?atoi(argv[4]):80;
 if(m){fprintf(stderr,"precedence edges not supported\n");}
 vector<double> PO(n+1),PP(n+1);double G,E,C;
 auto build=[&](){G=E=0;C=0;PO[0]=PP[0]=0;for(int k=0;k<n;k++){C+=pin[p[k]]*(L0+PO[k])+pout[p[k]]*o[p[k]];PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];if(k){G+=S[(size_t)p[k-1]*n+p[k]];E+=R[(size_t)p[k-1]*n+p[k]];}}};
 auto obj=[&](double g,double e,double c){return log(Q+g)-c/B-.002*e;};
 build();double start=obj(G,E,C);fprintf(stderr,"start obj %.6f score %.4f\n",start,100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B-.002*E));
 auto sv=[&](int a,int b)->double{return a<0||b<0?0:S[(size_t)a*n+b];};auto rv=[&](int a,int b)->double{return a<0||b<0?0:R[(size_t)a*n+b];};
 int rounds=0;long long totImp3=0,totImp4=0;
 while(true){double cur=obj(G,E,C),bestD=1e-12;int bi=-1,bla=0,bj=0,blc=0;long long imp3=0,imp4=0;
  for(int i=0;i<n;i++)for(int la=1;la<=LM&&i+la<n;la++){
   for(int j=i+la;j<n&&j-(i+la)<=MM;j++)for(int lc=1;lc<=LM&&j+lc<=n;lc++){
    const int mid=j-(i+la);
    // windows
    bool ok=true;for(int k=0;k<lc&&ok;k++){int a=p[j+k],np=i+k;if(np<l[a]||np>r[a])ok=false;}
    for(int k=0;k<la&&ok;k++){int a=p[i+k],np=j+lc-la+k;if(np<l[a]||np>r[a])ok=false;}
    if(ok&&lc!=la)for(int k=i+la;k<j&&ok;k++){int a=p[k],np=k+lc-la;if(np<l[a]||np>r[a])ok=false;}
    if(!ok)continue;
    const int a0=i?p[i-1]:-1,A1=p[i],A2=p[i+la-1],C1=p[j],C2=p[j+lc-1],d0=j+lc<n?p[j+lc]:-1;
    double dG,dE;
    if(mid==0){dG=sv(a0,C1)+sv(C2,A1)+sv(A2,d0)-sv(a0,A1)-sv(A2,C1)-sv(C2,d0);dE=rv(a0,C1)+rv(C2,A1)+rv(A2,d0)-rv(a0,A1)-rv(A2,C1)-rv(C2,d0);}
    else{const int M1=p[i+la],M2=p[j-1];
     dG=sv(a0,C1)+sv(C2,M1)+sv(M2,A1)+sv(A2,d0)-sv(a0,A1)-sv(A2,M1)-sv(M2,C1)-sv(C2,d0);
     dE=rv(a0,C1)+rv(C2,M1)+rv(M2,A1)+rv(A2,d0)-rv(a0,A1)-rv(A2,M1)-rv(M2,C1)-rv(C2,d0);}
    const double OA=PO[i+la]-PO[i],PA=PP[i+la]-PP[i],OM=PO[j]-PO[i+la],PM=PP[j]-PP[i+la],OC=PO[j+lc]-PO[j],PC=PP[j+lc]-PP[j];
    const double dC=(OM*PA-OA*PM)+(OC*PM-OM*PC)+(OC*PA-OA*PC);
    if(C+dC>B)continue;
    const double d=obj(G+dG,E+dE,C+dC)-cur;
    if(d>1e-12){if(mid==0)imp3++;else imp4++;if(d>bestD){bestD=d;bi=i;bla=la;bj=j;blc=lc;}}
   }}
  if(rounds==0)fprintf(stderr,"improving moves in the start order: adjacent-exchange %lld, segment-swap %lld\n",imp3,imp4);
  totImp3+=imp3;totImp4+=imp4;
  if(bi<0)break;
  vector<int> np;np.insert(np.end(),p.begin(),p.begin()+bi);np.insert(np.end(),p.begin()+bj,p.begin()+bj+blc);np.insert(np.end(),p.begin()+bi+bla,p.begin()+bj);np.insert(np.end(),p.begin()+bi,p.begin()+bi+bla);np.insert(np.end(),p.begin()+bj+blc,p.end());
  p=np;build();rounds++;if(rounds<=12)fprintf(stderr,"round %d: i=%d la=%d mid=%d lc=%d gain %.6f\n",rounds,bi,bla,bj-bi-bla,blc,bestD);
 }
 double fin=obj(G,E,C);fprintf(stderr,"rounds %d final obj %.6f (+%.4f%%) score %.4f\n",rounds,fin,100*(fin-start),100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B-.002*E));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
