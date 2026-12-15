// Ruin-and-recreate LNS for CF 2291A, offline, from a given start order.
// usage: lns INSTANCE START_OUT BEST_OUT seconds seed [T0 T1 kmin kmax wS wC wE]
// objective f = log(Q+G) - Cost/B - 0.002*E  (monotone in points)
// wS/wC/wE reweight the gain/cost/risk terms used by INSERTION ONLY (acceptance always uses true f)
#include <vector>
#include <random>
#include <algorithm>
#include <numeric>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace std;
typedef long long ll;
int n; ll L0, B; vector<double> Q; vector<ll> O, pin, pout; vector<float> S, R;
vector<vector<int>> pred, succ; vector<int> lw, rw; double Qs;
static inline float s_(int a,int b){return S[a*n+b];}
static inline float r_(int a,int b){return R[a*n+b];}
mt19937_64 rng;
double urand(){return (rng()>>11)*(1.0/9007199254740992.0);}
int irand(int k){return rng()%k;}

struct Eval{ double f; ll cost; double G,E; bool ok; };
Eval evaluate(const vector<int>& ord){
    Eval e; e.ok=true; vector<int> pos(n);
    for(int k=0;k<n;k++){int a=ord[k];pos[a]=k; if(k+1<lw[a]||k+1>rw[a]) e.ok=false;}
    for(int a=0;a<n;a++) for(int b:succ[a]) if(pos[a]>=pos[b]) e.ok=false;
    ll ctx=L0,c=0; double G=0,E=0;
    for(int k=0;k<n;k++){int a=ord[k]; c+=pin[a]*ctx+pout[a]*O[a]; ctx+=O[a]; if(k+1<n){G+=s_(a,ord[k+1]);E+=r_(a,ord[k+1]);}}
    if(c>B) e.ok=false;
    e.cost=c;e.G=G;e.E=E; e.f=log(Qs+G)-(double)c/B-0.002*E; return e;
}

// or-opt descent (segment len 1..LM moved up to D positions), exact objective, first-improvement
int DESC_D=60, DESC_LM=4;
long descend(vector<int>& p, int maxPass){
    vector<int> ps(n); vector<double> PO(n+1),PP(n+1); double G=0,E=0,C=0;
    auto rb=[&](){for(int k=0;k<n;k++){ps[p[k]]=k;PO[k+1]=PO[k]+O[p[k]];PP[k+1]=PP[k]+pin[p[k]];}};
    rb(); for(int k=0;k+1<n;k++){G+=s_(p[k],p[k+1]);E+=r_(p[k],p[k+1]);}
    long moves=0;
    vector<int> idx(n); iota(idx.begin(),idx.end(),0);
    for(int pass=0;pass<maxPass;pass++){
        bool any=false; shuffle(idx.begin(),idx.end(),rng);
        for(int ii=0;ii<n;ii++){ int i=idx[ii];
          for(int L=1;L<=DESC_LM && i+L<=n;L++){
            double lq=log(Qs+G); double OX=PO[i+L]-PO[i], PX=PP[i+L]-PP[i];
            int x1=p[i], xl=p[i+L-1]; int a=i?p[i-1]:-1, b=i+L<n?p[i+L]:-1;
            double rmG=0,rmE=0; if(a>=0){rmG-=s_(a,x1);rmE-=r_(a,x1);} if(b>=0){rmG-=s_(xl,b);rmE-=r_(xl,b);} if(a>=0&&b>=0){rmG+=s_(a,b);rmE+=r_(a,b);}
            double bestv=1e-13; int bj=-1; double bdG=0,bdE=0,bdC=0;
            // forward: insert after position j (j>=i+L), X goes between p[j] and p[j+1]
            { double dC=0; int jm=min(n-1,i+L-1+DESC_D);
              for(int j=i+L;j<=jm;j++){ int y=p[j];
                if(j-L+1<lw[y]) break;              // y moves to j-L (0-based) -> 1-based j-L+1
                if(j-i+1>rw[xl]-0 && false) break;
                bool bad=false; for(int u:pred[y]) if(ps[u]>=i&&ps[u]<i+L){bad=true;break;} if(bad) break;
                // x at k moves to k+(j-i-L+1)
                int sh=j-i-L+1; bool wb=false; for(int k=i;k<i+L;k++) if(k+sh+1>rw[p[k]]){wb=true;break;} if(wb) break;
                dC += (double)O[y]*PX - OX*(double)pin[y];
                int nx = j+1<n? p[j+1]:-1;
                double dG=rmG+s_(y,x1), dE=rmE+r_(y,x1);
                if(nx>=0){dG+=s_(xl,nx)-s_(y,nx); dE+=r_(xl,nx)-r_(y,nx);}
                bool winok=true; for(int k=i;k<i+L;k++) if(k+sh+1<lw[p[k]]){winok=false;break;}
                if(!winok) continue;
                double v=log(Qs+G+dG)-lq - dC/B - 0.002*dE;
                if(v>bestv){bestv=v;bj=j;bdG=dG;bdE=dE;bdC=dC;}
              } }
            // backward: X goes between p[j-1] and p[j], j<i
            { double dC=0; int jm=max(0,i-DESC_D);
              for(int j=i-1;j>=jm;j--){ int y=p[j];
                if(j+L+1>rw[y]) break;
                bool bad=false; for(int u:succ[y]) if(ps[u]>=i&&ps[u]<i+L){bad=true;break;} if(bad) break;
                int sh=i-j; bool wb=false; for(int k=i;k<i+L;k++) if(k-sh+1<lw[p[k]]){wb=true;break;} if(wb) break;
                dC += OX*(double)pin[y] - (double)O[y]*PX;
                int pv = j>0? p[j-1]:-1;
                double dG=rmG+s_(xl,y), dE=rmE+r_(xl,y);
                if(pv>=0){dG+=s_(pv,x1)-s_(pv,y); dE+=r_(pv,x1)-r_(pv,y);}
                bool winok=true; for(int k=i;k<i+L;k++) if(k-sh+1>rw[p[k]]){winok=false;break;}
                if(!winok) continue;
                double v=log(Qs+G+dG)-lq - dC/B - 0.002*dE;
                if(v>bestv){bestv=v;bj=j;bdG=dG;bdE=dE;bdC=dC;}
              } }
            if(bj>=0){
                if(bj>i) rotate(p.begin()+i,p.begin()+i+L,p.begin()+bj+1);
                else rotate(p.begin()+bj,p.begin()+i,p.begin()+i+L);
                G+=bdG;E+=bdE;C+=bdC; rb(); moves++; any=true; break;
            }
          }
        }
        if(!any) break;
    }
    return moves;
}
double wS=1,wC=1,wE=1;
// recreate: insert agents of 'rem' into seq. returns false if stuck.
// mode 0: given order; mode 1: regret-2 ; noise: multiplicative blink noise on deltas
bool recreate(vector<int>& seq, vector<int> rem, int mode, double noise, double Gcur){
    int tot=n;
    vector<ll> preO, sufP; vector<int> posq(n,-1);
    auto rebuild=[&](){int m=seq.size(); preO.assign(m+1,0); sufP.assign(m+1,0);
        for(int i=0;i<m;i++){preO[i+1]=preO[i]+O[seq[i]]; posq[seq[i]]=i;}
        for(int i=m-1;i>=0;i--) sufP[i]=sufP[i+1]+pin[seq[i]];};
    for(int a:rem) posq[a]=-1;
    rebuild();
    double G=0; for(size_t i=0;i+1<seq.size();i++) G+=s_(seq[i],seq[i+1]);
    vector<char> inrem(n,0); for(int a:rem) inrem[a]=1;
    int remcnt=rem.size();
    while(remcnt>0){
        int m=seq.size();
        // global window limits for this step
        int loW=0, hiW=m;
        for(int j=0;j<m;j++){int x=seq[j];
            if(j+1>=rw[x]) loW=max(loW,j+1);              // cannot insert at i<=j
            if(j+1+remcnt-1 < lw[x]) hiW=min(hiW,j);      // must insert at i<=j  (if inserted after, max pos j+remcnt-1+1 < l)
        }
        int pickIdx=-1, pickPos=-1; double pickVal=-1e300, pickReg=-1e300;
        int cand_end = (mode==1)? (int)rem.size() : 1;
        for(int ci=0; ci<(int)rem.size() && ci<cand_end; ci++){
            int a=rem[ci];
            int lo=loW, hi=hiW;
            for(int p:pred[a]) if(posq[p]>=0) lo=max(lo,posq[p]+1);
            for(int s:succ[a]) if(posq[s]>=0) hi=min(hi,posq[s]);
            // own window: final pos in [i+1, i+1+remcnt-1]
            lo=max(lo, lw[a]-remcnt); hi=min(hi, rw[a]-1);
            double b1=-1e300,b2=-1e300; int bi=-1;
            double lq=log(Qs+G);
            for(int i=lo;i<=hi;i++){
                int pv = i>0? seq[i-1]:-1, nx = i<m? seq[i]:-1;
                double dG=0,dE=0;
                if(pv>=0){dG+=s_(pv,a);dE+=r_(pv,a);}
                if(nx>=0){dG+=s_(a,nx);dE+=r_(a,nx);}
                if(pv>=0&&nx>=0){dG-=s_(pv,nx);dE-=r_(pv,nx);}
                double dc = (double)pin[a]*(double)(L0+preO[i]) + (double)O[a]*(double)sufP[i];
                double v = wS*(log(Qs+G+dG)-lq) - wC*dc/B - wE*0.002*dE;
                if(noise>0) v -= noise*urand();
                if(v>b1){b2=b1;b1=v;bi=i;} else if(v>b2) b2=v;
            }
            if(bi<0) return false;
            if(mode==1){ double reg = (b2<-1e299? 1e9 : b1-b2) ;
                if(reg>pickReg || (reg==pickReg && b1>pickVal)){pickReg=reg;pickVal=b1;pickIdx=ci;pickPos=bi;} }
            else {pickIdx=ci;pickPos=bi;}
        }
        int a=rem[pickIdx]; int i=pickPos;
        int pv = i>0? seq[i-1]:-1, nx = i<m? seq[i]:-1;
        if(pv>=0) G+=s_(pv,a); if(nx>=0) G+=s_(a,nx); if(pv>=0&&nx>=0) G-=s_(pv,nx);
        seq.insert(seq.begin()+i,a); rem.erase(rem.begin()+pickIdx); remcnt--;
        rebuild();
    }
    (void)Gcur; (void)tot;
    return true;
}

int main(int argc,char**argv){
    FILE* fi=fopen(argv[1],"r");
    auto rd=[&](){double x; if(fscanf(fi,"%lf",&x)!=1) exit(3); return x;};
    n=(int)rd(); L0=(ll)rd(); B=(ll)rd();
    Q.resize(n);O.resize(n);pin.resize(n);pout.resize(n); Qs=0;
    for(int i=0;i<n;i++){Q[i]=rd();O[i]=(ll)rd();pin[i]=(ll)rd();pout[i]=(ll)rd();Qs+=Q[i];}
    S.resize(n*n);R.resize(n*n);
    for(int i=0;i<n*n;i++) S[i]=rd(); for(int i=0;i<n*n;i++) R[i]=rd();
    int m=(int)rd(); pred.assign(n,{});succ.assign(n,{});
    for(int i=0;i<m;i++){int u=(int)rd()-1,v=(int)rd()-1; succ[u].push_back(v); pred[v].push_back(u);}
    lw.resize(n);rw.resize(n); for(int i=0;i<n;i++){lw[i]=(int)rd();rw[i]=(int)rd();}
    fclose(fi);
    vector<int> cur(n); {FILE* fo=fopen(argv[2],"r"); for(int i=0;i<n;i++){int x; if(fscanf(fo,"%d",&x)!=1) exit(4); cur[i]=x-1;} fclose(fo);}
    double secs=atof(argv[4]); rng.seed(atoll(argv[5]));
    double T0= argc>6? atof(argv[6]):2e-5, T1= argc>7? atof(argv[7]):1e-7;
    int kmin= argc>8? atoi(argv[8]):5, kmax= argc>9? atoi(argv[9]):60;
    if(argc>10) wS=atof(argv[10]); if(argc>11) wC=atof(argv[11]); if(argc>12) wE=atof(argv[12]);
    if(getenv("SCRATCH")){ // EDF construction on precedence-tightened windows, then descent
        vector<int> L2(lw),R2(rw),deg(n),top; for(int i=0;i<n;i++){deg[i]=pred[i].size(); if(!deg[i]) top.push_back(i);}
        for(size_t t=0;t<top.size();t++) for(int v:succ[top[t]]) if(!--deg[v]) top.push_back(v);
        for(int u:top) for(int v:succ[u]) L2[v]=max(L2[v],L2[u]+1);
        for(int t=n-1;t>=0;t--) for(int v:succ[top[t]]) R2[top[t]]=min(R2[top[t]],R2[v]-1);
        vector<char> used(n,0); vector<int> seq;
        for(int t=1;t<=n;t++){ int a=-1; for(int u=0;u<n;u++) if(!used[u]&&L2[u]<=t){ bool ok=true; for(int p:pred[u]) if(!used[p]) ok=false; if(!ok) continue;
                if(a<0||R2[u]<R2[a]||(R2[u]==R2[a]&&(double)O[u]*pin[a]<(double)O[a]*pin[u])) a=u; }
            if(a<0){fprintf(stderr,"edf fail\n"); return 1;} used[a]=1; seq.push_back(a); }
        cur=seq; fprintf(stderr,"scratch EDF ok=%d f=%.6f\n",evaluate(cur).ok,evaluate(cur).f);
        descend(cur,1000); fprintf(stderr,"after descent f=%.6f\n",evaluate(cur).f);
    }
    int doDesc = getenv("DESC")? atoi(getenv("DESC")) : 0;
    if(getenv("DESC0")){ long mv=descend(cur,1000); fprintf(stderr,"initial descent moves %ld\n",mv);}
    Eval ec=evaluate(cur); fprintf(stderr,"start f=%.9f ok=%d cost/B=%.6f G=%.3f E=%.3f pts=%.8f\n",ec.f,ec.ok,(double)ec.cost/B,ec.G,ec.E,
        100.0*(Qs+ec.G)/(Qs+100.0*(n-1))*exp(ec.f-log(Qs+ec.G)));
    vector<int> best=cur; Eval eb=ec;
    // smith rank
    vector<int> sm(n); iota(sm.begin(),sm.end(),0);
    sort(sm.begin(),sm.end(),[&](int a,int b){return (double)O[a]*pin[b] < (double)O[b]*pin[a];});
    vector<int> srank(n); for(int i=0;i<n;i++) srank[sm[i]]=i;
    auto t0=chrono::steady_clock::now(); long failR=0; double dsum[8]={0},dmax[8]; long dcnt[8]={0}; for(int q=0;q<8;q++) dmax[q]=-1e9;
    long it=0, acc=0, fail=0, impr=0; vector<long> opImp(8,0), opTry(8,0);
    while(true){
        double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
        if(el>secs) break;
        double fr=el/secs; double T=T0*pow(T1/T0,fr);
        it++;
        int k=kmin+irand(kmax-kmin+1); if(k>n-2) k=n-2;
        int op=irand(5); opTry[op]++;
        vector<char> rm(n,0);
        vector<int> posc(n); for(int i=0;i<n;i++) posc[cur[i]]=i;
        if(op==0){ for(int c=0;c<k;){int a=irand(n); if(!rm[a]){rm[a]=1;c++;}} }
        else if(op==1){ int st=irand(n-k+1); for(int i=st;i<st+k;i++) rm[cur[i]]=1; }
        else if(op==2){ // related by link
            int a=irand(n); rm[a]=1; vector<pair<float,int>> v; for(int x=0;x<n;x++) if(x!=a) v.push_back({-(s_(a,x)+s_(x,a)+ 20*(float)urand()),x});
            sort(v.begin(),v.end()); for(int i=0;i<k-1;i++) rm[v[i].second]=1; }
        else if(op==3){ // block + random
            int kb=k/2; int st=irand(n-kb+1); for(int i=st;i<st+kb;i++) rm[cur[i]]=1;
            for(int c=0;c<k-kb;){int a=irand(n); if(!rm[a]){rm[a]=1;c++;}} }
        else { // far from smith rank (randomised)
            vector<pair<double,int>> v; for(int x=0;x<n;x++) v.push_back({-(abs(posc[x]-srank[x])+ 30*urand()),x});
            sort(v.begin(),v.end()); for(int i=0;i<k;i++) rm[v[i].second]=1; }
        vector<int> seq, rem; for(int i=0;i<n;i++){ if(rm[cur[i]]) rem.push_back(cur[i]); else seq.push_back(cur[i]); }
        int mode = (urand()<0.3)?1:0;
        if(mode==0){ int ro=irand(3);
            if(ro==0) shuffle(rem.begin(),rem.end(),rng);
            else if(ro==1) sort(rem.begin(),rem.end(),[&](int a,int b){return srank[a]<srank[b];});
            else sort(rem.begin(),rem.end(),[&](int a,int b){return rw[a]-lw[a] < rw[b]-lw[b];}); }
        double noise = urand()<0.5? 0 : 1e-4*urand();
        if(!recreate(seq,rem,mode,noise,0)){fail++;failR++;continue;}
        if(doDesc) descend(seq, doDesc);
        Eval e=evaluate(seq);
        if(!e.ok){fail++;continue;}
        { double d=e.f-ec.f; dsum[op]+=d; dcnt[op]++; if(d>dmax[op]) dmax[op]=d; }
        if(e.f>=ec.f || urand()<exp((e.f-ec.f)/T)){ if(e.f>ec.f+1e-12) acc++; cur=seq; ec=e;
            if(e.f>eb.f+1e-12){ eb=e; best=seq; impr++; opImp[op]++;
                FILE* fo=fopen(argv[3],"w"); for(int x:best) fprintf(fo,"%d ",x+1); fprintf(fo,"\n"); fclose(fo);} }
    }
    double ptsb=100.0*(Qs+eb.G)/(Qs+100.0*(n-1))*exp(-(double)eb.cost/B-0.002*eb.E);
    fprintf(stderr,"done it=%ld acc=%ld fail=%ld impr=%ld best f=%.9f pts=%.8f ops:",it,acc,fail,impr,eb.f,ptsb);
    for(int o=0;o<5;o++) fprintf(stderr," %ld/%ld",opImp[o],opTry[o]); fprintf(stderr," failR=%ld\n",failR);
    for(int o=0;o<5;o++) fprintf(stderr,"op%d mean d %.6f max d %.7f n %ld\n",o,dcnt[o]?dsum[o]/dcnt[o]:0,dmax[o],dcnt[o]);
    FILE* fo=fopen(argv[3],"w"); for(int x:best) fprintf(fo,"%d ",x+1); fprintf(fo,"\n"); fclose(fo);
}
