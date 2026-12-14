// apn INSTANCE ORDER OUT [D] : assignment neighbourhood (Sarvanov-Doroshko / Gutin) on a path.
// Remove the agents at positions of one parity (optionally shifted by a block offset), keep the skeleton, and re-insert all removed agents
// into the vacated slots by ONE max-weight assignment: value(x, slot g) = w(a_g,x) + w(x,b_g) - kap*dCost(x -> pos_g) where a_g,b_g are
// the skeleton neighbours of slot g and dCost is the exact single-agent relocation cost against the current order (first-order: other
// removed agents assumed in place). Windows exact per slot; |pos - old pos| <= D. Every candidate order is scored EXACTLY and accepted
// only if feasible (windows, precedence, budget) and better. Iterate parities until no gain.
#include <bits/stdc++.h>
#include <random>
using namespace std;typedef long long ll;
double KAP=1;int n;ll L0,Bb;double Q;vector<ll>o,pin,pout;vector<double>S,R;vector<pair<int,int>>E;vector<int>lw,rw;vector<vector<int>>pr,su;
double score(const vector<int>&p,bool*ok=nullptr){vector<int>pos(n);for(int k=0;k<n;k++)pos[p[k]]=k;bool f=true;
 for(int k=0;k<n;k++)if(k<lw[p[k]]||k>rw[p[k]])f=false;for(auto&e:E)if(pos[e.first]>pos[e.second])f=false;
 ll t=L0;__int128 c=0;double G=0,Er=0;for(int k=0;k<n;k++){c+=(__int128)pin[p[k]]*t+(__int128)pout[p[k]]*o[p[k]];t+=o[p[k]];if(k+1<n){G+=S[(size_t)p[k]*n+p[k+1]];Er+=R[(size_t)p[k]*n+p[k+1]];}}
 if((double)c>(double)Bb)f=false;if(ok)*ok=f;double U=Q+100.0*(n-1);return 100*(Q+G)/U*exp(-(double)c/Bb)*exp(-.002*Er);}
// max-weight assignment (Hungarian, min form on -w), m x m
vector<int> hung(const vector<double>&a,int m){ // a[i*m+j] cost (min)
 vector<double>u(m+1),v(m+1);vector<int>p(m+1),way(m+1);
 for(int i=1;i<=m;i++){p[0]=i;int j0=0;vector<double>minv(m+1,1e18);vector<char>used(m+1,0);
  do{used[j0]=1;int i0=p[j0],j1=0;double d=1e18;for(int j=1;j<=m;j++)if(!used[j]){double c=a[(size_t)(i0-1)*m+j-1]-u[i0]-v[j];if(c<minv[j]){minv[j]=c;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
   for(int j=0;j<=m;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 vector<int>r(m);for(int j=1;j<=m;j++)r[p[j]-1]=j-1;return r;}
int main(int argc,char**argv){FILE*fi=fopen(argv[1],"r");fscanf(fi,"%d %lld %lld",&n,&L0,&Bb);o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){double q;fscanf(fi,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}S.resize((size_t)n*n);R.resize((size_t)n*n);
 for(auto&x:S)fscanf(fi,"%lf",&x);for(auto&x:R)fscanf(fi,"%lf",&x);int m;fscanf(fi,"%d",&m);E.resize(m);for(auto&e:E){fscanf(fi,"%d %d",&e.first,&e.second);e.first--;e.second--;}
 pr.assign(n,{});su.assign(n,{});for(auto&e:E){su[e.first].push_back(e.second);pr[e.second].push_back(e.first);}
 lw.resize(n);rw.resize(n);for(int i=0;i<n;i++){fscanf(fi,"%d %d",&lw[i],&rw[i]);lw[i]--;rw[i]--;}fclose(fi);
 vector<int>p(n);{FILE*f=fopen(argv[2],"r");for(int k=0;k<n;k++){fscanf(f,"%d",&p[k]);p[k]--;}fclose(f);}
 int D=argc>4?atoi(argv[4]):60;if(getenv("KAP"))KAP=atof(getenv("KAP"));double s0=score(p),best=s0;int acc=0,tries=0;
 // block patterns: remove positions with (k/blk)%2==par for blk in {1,2,3}: blk>1 removes runs, reinserted as single agents still (gaps = runs)
 mt19937 rng(7);int NT=getenv("NT")?atoi(getenv("NT")):40;
 for(int round=0;round<1;round++){bool any=false;
  for(int par=0;par<NT;par++){vector<char>isr(n,0);{int last=-2;for(int k=0;k<n;k++)if(k>last+1&&rng()%2){isr[k]=1;last=k;}}
   double G=0;for(int k=0;k+1<n;k++)G+=S[(size_t)p[k]*n+p[k+1]];double lam=1.0/(Q+G);
   auto w=[&](int a,int b){return lam*S[(size_t)a*n+b]-.002*R[(size_t)a*n+b];};
   vector<int>rem;for(int k=0;k<n;k++)if(isr[k])rem.push_back(k);int M=rem.size();
   // prefix sums along current order
   vector<double>PO(n+1,0),PP(n+1,0);for(int k=0;k<n;k++){PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];}
   vector<int>posc(n);for(int k=0;k<n;k++)posc[p[k]]=k;
   auto precOK=[&](int x,int kg){for(int e:pr[x]){int k=posc[e];if(!isr[k]&&k>=kg)return false;}for(int e:su[x]){int k=posc[e];if(!isr[k]&&k<=kg)return false;}return true;};
   vector<double>a((size_t)M*M,1e9);
   for(int i=0;i<M;i++){int kx=rem[i],x=p[kx];for(int g=0;g<M;g++){int kg=rem[g];if(abs(kg-kx)>D)continue;if(kg<lw[x]||kg>rw[x])continue;if(!precOK(x,kg))continue;
     double val=0;if(kg>0)val+=w(p[kg-1],x);if(kg+1<n)val+=w(x,p[kg+1]);
     // neighbours of slot are skeleton agents (other parity) -> fine; exact single relocation cost
     double dc;if(kg>kx){double Om=PO[kg+1]-PO[kx+1],Pm=PP[kg+1]-PP[kx+1];dc=Om*(double)pin[x]-(double)o[x]*Pm;}
       else if(kg<kx){double Om=PO[kx]-PO[kg],Pm=PP[kx]-PP[kg];dc=(double)o[x]*Pm-Om*(double)pin[x];}else dc=0;
     val-=KAP*dc/Bb;a[(size_t)i*M+g]=-val;}}
   // fix: w lambda with -1 guard
   {long fin=0;for(auto v:a)fin+=v<1e8;if(0)fprintf(stderr,"finite %ld of %d rows\n",fin,M);}
   vector<int>as=hung(a,M);{int mv=0,bd=0;double tv=0,iv=0;for(int i=0;i<M;i++){mv+=as[i]!=i;bd+=a[(size_t)i*M+as[i]]>=1e8;tv+=a[(size_t)i*M+as[i]];iv+=a[(size_t)i*M+i];}if(0)fprintf(stderr,"moved %d bad %d obj %.6f ident %.6f\n",mv,bd,tv,iv);}vector<char>vis(M,0);int ncyc=0,acyc=0;
   for(int i0=0;i0<M;i0++){if(vis[i0]||as[i0]==i0){vis[i0]=1;continue;}vector<int>cyc;int i=i0;while(!vis[i]){vis[i]=1;cyc.push_back(i);i=as[i];}
    bool bad=false;for(int c:cyc)if(a[(size_t)c*M+as[c]]>=1e8)bad=true;if(bad)continue;ncyc++;
    vector<int>q=p;for(int c:cyc)q[rem[as[c]]]=p[rem[c]];bool ok;double s=score(q,&ok);tries++;{double pv=0;for(int c:cyc)pv+=-a[(size_t)c*M+as[c]]+a[(size_t)c*M+c];if(0)fprintf(stderr,"  cyc len %zu ok %d pred %+.6f real %+.6f\n",cyc.size(),ok,pv,(s-best)/best);}
    if(ok&&s>best+1e-12){best=s;p=q;acc++;acyc++;any=true;}}
   if(0)fprintf(stderr,"par %d cycles %d applied %d best %.4f\n",par,ncyc,acyc,best);
  }
  if(!any)break;}
 FILE*fo=fopen(argv[3],"w");for(int k=0;k<n;k++)fprintf(fo,"%d%c",p[k]+1,k+1==n?'\n':' ');fclose(fo);
 printf("%s start %.4f apn %.4f gain %+.4f%% accepted %d/%d\n",argv[1],s0,best,100*(best/s0-1),acc,tries);}
