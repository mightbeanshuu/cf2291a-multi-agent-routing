// swin: sliding-window beam-LNS kill test (Gemini consult11 idea 2).
// usage: swin INSTANCE PERM  [env M=64 STRIDE=24 W=4000 SWEEPS=3 SECS=0]
// Re-optimises each contiguous window [L,L+M) of the permutation with a beam over (mask,last),
// prefix and suffix fixed. Exact objective log(Q+G) - C/B - 0.002E evaluated for accept.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
int n; ll L0,B; vector<double> Q; vector<ll> O,pin,pout; vector<vector<float>> S,R;
vector<vector<int>> pred; vector<int> lo,hi; double Qs;
double fullObj(const vector<int>&p,double*pts=nullptr,bool*ok=nullptr){
  double G=0,E=0; long double C=0; long double T=L0;
  for(int k=0;k<n;k++){int a=p[k];C+=(long double)pin[a]*T+(long double)pout[a]*O[a];T+=O[a];if(k+1<n){G+=S[a][p[k+1]];E+=R[a][p[k+1]];}}
  bool v=C<=B; vector<int> pos(n);for(int k=0;k<n;k++)pos[p[k]]=k;
  for(int i=0;i<n;i++){if(pos[i]+1<lo[i]||pos[i]+1>hi[i])v=false;for(int u:pred[i])if(pos[u]>pos[i])v=false;}
  if(ok)*ok=v; double U=Qs+100.0*(n-1);
  if(pts)*pts=100.0*(Qs+G)/U*exp(-(double)(C/B))*exp(-0.002*E);
  return log(Qs+G)-(double)(C/B)-0.002*E;
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); fscanf(f,"%d %lld %lld",&n,&L0,&B); Q.resize(n);O.resize(n);pin.resize(n);pout.resize(n);
  for(int i=0;i<n;i++)fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pin[i],&pout[i]);
  S.assign(n,vector<float>(n));R.assign(n,vector<float>(n));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)fscanf(f,"%f",&S[i][j]);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)fscanf(f,"%f",&R[i][j]);
  int m;fscanf(f,"%d",&m);pred.assign(n,{});for(int e=0;e<m;e++){int u,v;fscanf(f,"%d %d",&u,&v);pred[v-1].push_back(u-1);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)fscanf(f,"%d %d",&lo[i],&hi[i]);fclose(f);
  Qs=0;for(double q:Q)Qs+=q;
  vector<int> p(n);{FILE*g=fopen(argv[2],"r");for(int k=0;k<n;k++){fscanf(g,"%d",&p[k]);p[k]--;}fclose(g);}
  int M=getenv("M")?atoi(getenv("M")):64, STR=getenv("STRIDE")?atoi(getenv("STRIDE")):24, W=getenv("W")?atoi(getenv("W")):4000, SW=getenv("SWEEPS")?atoi(getenv("SWEEPS")):3;
  M=min(M,min(n,64));
  double pts0,cur=fullObj(p,&pts0); bool ok0; fullObj(p,nullptr,&ok0);
  fprintf(stderr,"start pts %.4f valid %d\n",pts0,(int)ok0);
  // current G for linearisation
  auto curG=[&](){double G=0;for(int k=0;k+1<n;k++)G+=S[p[k]][p[k+1]];return G;};
  int acc=0,tried=0;
  struct St{ull mask;int last;double v;int par;};
  for(int sw=0;sw<SW;sw++){
    vector<int> starts; for(int L=0;L+M<=n;L+=STR)starts.push_back(L); if(starts.empty()||starts.back()+M<n)starts.push_back(n-M);
    if(sw&1)reverse(starts.begin(),starts.end());
    for(int L:starts){
      tried++; double G0=curG(); double a=1.0/(Qs+G0);
      vector<int> ag(p.begin()+L,p.begin()+L+M);
      // local index sorted by Smith ratio not needed for exactness here
      int LA=getenv("LA")?atoi(getenv("LA")):1; vector<int> sm(M); iota(sm.begin(),sm.end(),0); sort(sm.begin(),sm.end(),[&](int A,int Bq){return (double)O[ag[A]]*pin[ag[Bq]]<(double)O[ag[Bq]]*pin[ag[A]];});
      vector<ull> pm(M,0); vector<int> loc(n,-1); for(int i=0;i<M;i++)loc[ag[i]]=i;
      for(int i=0;i<M;i++)for(int u:pred[ag[i]])if(loc[u]>=0)pm[i]|=1ULL<<loc[u];
      int prv=L>0?p[L-1]:-1, nxt=L+M<n?p[L+M]:-1;
      // edge weights within window
      vector<double> w(M*M), w0(M,0), w1(M,0);
      for(int i=0;i<M;i++){for(int j=0;j<M;j++)w[i*M+j]=a*S[ag[i]][ag[j]]-0.002*R[ag[i]][ag[j]];
        if(prv>=0)w0[i]=a*S[prv][ag[i]]-0.002*R[prv][ag[i]]; if(nxt>=0)w1[i]=a*S[ag[i]][nxt]-0.002*R[ag[i]][nxt];}
      // per-mask sumO needed: maintain in state incrementally via vector
      vector<vector<St>> lay(M+1); vector<vector<double>> sumO(M+1);
      lay[0].push_back({0ULL,-1,0.0,-1}); sumO[0].push_back(0); vector<int> opar(M+1,-1); opar[0]=0;
      bool dead=false;
      for(int k=0;k<M;k++){
        int posk=L+k+1; // 1-based position
        vector<St> cand; vector<double> cso, hv; cand.reserve(lay[k].size()*8);
        for(int s=0;s<(int)lay[k].size();s++){const St&st=lay[k][s];
          for(int x=0;x<M;x++){ if(st.mask>>x&1)continue; int ax=ag[x];
            if(posk<lo[ax]||posk>hi[ax])continue; if((st.mask&pm[x])!=pm[x])continue;
            double dv=-(double)pin[ax]*sumO[k][s]/B; dv+= st.last<0?(prv>=0?w0[x]:0):w[st.last*M+x];
            if(k==M-1&&nxt>=0)dv+=w1[x];
            ull nm=st.mask|1ULL<<x; double nso=sumO[k][s]+O[ax];
            // feasibility: every unplaced y must still fit: hi[y] >= posk+1
            bool fe=true; for(int y=0;y<M&&fe;y++) if(!(nm>>y&1) && hi[ag[y]]<posk+1) fe=false;
            if(!fe)continue;
            double h=0;
            if(LA){ // best incoming link for each unplaced y from unplaced or x ; Smith LB on remaining internal cost ; exact cross term
              double cross=0,lb=0,acc2=0;
              for(int t=0;t<M;t++){int y=sm[t]; if(nm>>y&1)continue; double b=w[x*M+y]; for(int z=0;z<M;z++) if(!(nm>>z&1)&&z!=y&&w[z*M+y]>b)b=w[z*M+y]; h+=b;
                cross+= (double)pin[ag[y]]*nso; lb+=(double)pin[ag[y]]*acc2; acc2+=O[ag[y]];}
              if(k==M-1)h=0; else h-= (cross+lb)/B;
            }
            cand.push_back({nm,x,st.v+dv,s}); cso.push_back(nso); hv.push_back(h);}
        }
        if(cand.empty()){dead=true;break;}
        // dedup by (mask,last) keep best
        vector<int> idx(cand.size()); iota(idx.begin(),idx.end(),0);
        // protected original prefix state
        int orig=-1; if(opar[k]>=0) for(int id=0;id<(int)cand.size();id++) if(cand[id].par==opar[k]&&cand[id].last==loc[p[L+k]]){orig=id;break;}
        sort(idx.begin(),idx.end(),[&](int A,int Bq){return cand[A].v+hv[A]>cand[Bq].v+hv[Bq];});
        unordered_set<ull> seen; seen.reserve(W*2);
        for(int id:idx){ull h=cand[id].mask*1000003ULL^(ull)(cand[id].last+1)*0x9E3779B97F4A7C15ULL;
          if(id==orig){opar[k+1]=lay[k+1].size();}
          else if(!seen.insert(h).second)continue;
          if(id==orig){seen.insert(h);}
          lay[k+1].push_back(cand[id]); sumO[k+1].push_back(cso[id]); if((int)lay[k+1].size()>=W)break;}
        if(orig>=0&&opar[k+1]<0){opar[k+1]=lay[k+1].size();lay[k+1].push_back(cand[orig]);sumO[k+1].push_back(cso[orig]);}
      }
      if(dead)continue;
      // reconstruct best
      int bi=0; for(int t=1;t<(int)lay[M].size();t++) if(lay[M][t].v>lay[M][bi].v)bi=t; vector<int> seq(M); int s=bi;
      for(int k=M;k>=1;k--){seq[k-1]=ag[lay[k][s].last]; s=lay[k][s].par;}
      vector<int> q=p; for(int k=0;k<M;k++)q[L+k]=seq[k];
      // original window value under same linearised model
      {double ov=0,so=0;for(int k=0;k<M;k++){int x=loc[p[L+k]];ov+=-(double)pin[p[L+k]]*so/B;so+=O[p[L+k]];ov+= k==0?(prv>=0?w0[x]:0):w[loc[p[L+k-1]]*M+x]; if(k==M-1&&nxt>=0)ov+=w1[x];}
       if(getenv("DIAG"))fprintf(stderr,"  L=%d best-orig=%.3e\n",L,lay[M][bi].v-ov);}
      bool ok; double nv=fullObj(q,nullptr,&ok);
      if(ok&&nv>cur+1e-12){p=q;cur=nv;acc++;}
    }
    double pt; fullObj(p,&pt); fprintf(stderr,"sweep %d pts %.4f accepted %d/%d\n",sw,pt,acc,tried);
  }
  for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
