// icb: incumbent-completion band beam (full-length Balas-Simonetti-style beam keyed by the exact
// score of "prefix + remaining agents in incumbent order").
// Window at depth k = incumbent positions [k-d, k+d] (bit b <-> position k-d+b), 2d+1 <= 64 bits.
#include <cstdint>
#include <cstring>
struct IcbStat{double s0=0,s1=0;int passes=0,improved=0,W=0;double tBand=0;};
static IcbStat icbStat;static long long icbDbgOk=0;
static std::vector<int> icbPass(int n,long long L0,long long B,double Q,const std::vector<long long>&o,const std::vector<long long>&pin,
  const std::vector<long long>&pout,const double*S,const double*R,const std::vector<std::vector<int>>&in,const std::vector<int>&l,
  const std::vector<int>&r,const std::vector<int>&P,int d,int W,const std::function<double()>&el,double deadline,double&outKey){
  using namespace std;
  const double iB=1.0/(double)B;
  vector<int>pos(n);for(int k=0;k<n;k++)pos[P[k]]=k;
  vector<int>maxPred(n,-1);for(int u=0;u<n;u++)for(int v:in[u])maxPred[u]=max(maxPred[u],pos[v]);
  double G0=0,E0=0;long long C0=0,tok=L0;
  for(int k=0;k<n;k++){int u=P[k];C0+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){G0+=S[P[k-1]*n+u];E0+=R[P[k-1]*n+u];}}
  auto keyOf=[&](double G,double E,long long C,int viol){if(C>B)return -1e300;return log(max(1e-100,Q+G))-(double)C*iB-.002*E-(viol?10.0+viol:0.0);};
  struct St{uint64_t mask;double G,E;long long C;double key;int par;int x;int viol;};
  vector<St>cur(1),nxt;
  { St s;s.mask=(d>=64)?~0ULL:((1ULL<<d)-1);s.G=G0;s.E=E0;s.C=C0;s.key=keyOf(G0,E0,C0,0);s.par=-1;s.x=-1;s.viol=0;cur[0]=s; }
  const double key0=cur[0].key;
  vector<int>hp((size_t)n*W),ha((size_t)n*W);
  vector<int>ht;vector<St>ch;
  int remA[64],remQ[64],remB[64];
  for(int k=0;k<n;k++){
    if((k&7)==0&&el()>deadline){outKey=-1e300;return {};}
    const int base=k-d;ch.clear();
    for(int si=0;si<(int)cur.size();si++){
      const St&s=cur[si];const int last=s.x;
      // collect remaining window agents
      int nr=0,nTight=0,tightIdx=-1;bool dead=false;
      for(int b=0;b<=2*d;b++){int i=base+b;if(i<0)continue;if(i>=n)break;if(s.mask>>b&1)continue;
        int x=P[i];int q=k+nr;remA[nr]=x;remQ[nr]=q;remB[nr]=b;nr++;
        if(r[x]<k){dead=true;break;}if(r[x]==k){nTight++;tightIdx=nr-1;}}
      if(dead||nTight>1||nr==0)continue;
      const bool forced0=!(s.mask&1)&&base>=0;
      int only=-1;if(nTight==1)only=tightIdx;
      if(forced0){if(only>=0&&only!=0)continue;only=0;}
      const int nxtOut=(k+d+1<n)?P[k+d+1]:-1;
      const int f=remA[0];
      long long Os=0,Ps=0;int tightBefore=0;
      for(int t=0;t<nr;t++){
        const int x=remA[t],q=remQ[t];
        if((only<0||only==t)&&l[x]<=k&&k<=r[x]&&(maxPred[x]<0||maxPred[x]<base||[&]{for(int v:in[x]){int pv=pos[v];if(pv>=base&&!(s.mask>>(pv-base)&1))return false;}return true;}())){
          St c;c.mask=(s.mask|(1ULL<<remB[t]))>>1;c.par=si;c.x=x;
          // viol of parent: agents in window rem with q out of [l,r]
          if(t==0){c.G=s.G;c.E=s.E;c.C=s.C;c.viol=s.viol;}
          else{
            const int pa=remA[t-1],nx=(t+1<nr)?remA[t+1]:nxtOut;
            double dG=S[x*n+f]-S[pa*n+x],dE=R[x*n+f]-R[pa*n+x];
            if(last>=0){dG+=S[last*n+x]-S[last*n+f];dE+=R[last*n+x]-R[last*n+f];}
            if(nx>=0){dG+=S[pa*n+nx]-S[x*n+nx];dE+=R[pa*n+nx]-R[x*n+nx];}
            c.G=s.G+dG;c.E=s.E+dE;c.C=s.C-pin[x]*Os+o[x]*Ps;
            int vx=(q<l[x]||q>r[x]);c.viol=s.viol-vx+tightBefore;
          }
          c.key=keyOf(c.G,c.E,c.C,c.viol);
#ifdef ICB_DBG
          if(((ch.size()*2654435761u)>>7)%97==0){ // exact check of completion
            vector<int>ord;ord.reserve(n);vector<char>pl(n,0);
            {vector<int>pre;int idx=si;for(int kk=k-1;kk>=0;kk--){pre.push_back(ha[(size_t)kk*W+idx]);idx=hp[(size_t)kk*W+idx];}
             reverse(pre.begin(),pre.end());for(int u:pre){ord.push_back(u);pl[u]=1;}}
            ord.push_back(x);pl[x]=1;for(int i=0;i<n;i++)if(!pl[P[i]])ord.push_back(P[i]);
            double G=0,E=0;long long C=0,tk=L0;int vi=0;for(int kk=0;kk<n;kk++){int u=ord[kk];C+=pin[u]*tk+pout[u]*o[u];tk+=o[u];if(kk){G+=S[ord[kk-1]*n+u];E+=R[ord[kk-1]*n+u];}vi+=(kk>r[u]||kk<l[u]);}
            if(fabs(G-c.G)>1e-6*max(1.0,fabs(G))||fabs(E-c.E)>1e-6*max(1.0,fabs(E))||C!=c.C||vi!=c.viol){fprintf(stderr,"DBG mismatch k %d t %d G %f/%f E %f/%f C %lld/%lld viol %d/%d\n",k,t,G,c.G,E,c.E,C,c.C,vi,c.viol);}
            else icbDbgOk++;
          }
#endif
          if(c.key>-1e299)ch.push_back(c);
        }
        Os+=o[x];Ps+=pin[x];tightBefore+=(q==r[x]);
      }
    }
    if(ch.empty()){outKey=-1e300;return {};}
    // dedupe by (mask,last): keep max key
    size_t hs=1;while(hs<2*ch.size())hs<<=1;ht.assign(hs,-1);
    nxt.clear();
    for(int i=0;i<(int)ch.size();i++){
      uint64_t h=(ch[i].mask*0x9E3779B97F4A7C15ULL)^((uint64_t)(ch[i].x+1)*0xC2B2AE3D27D4EB4FULL);h^=h>>29;
      size_t p=h&(hs-1);
      while(true){int j=ht[p];if(j<0){ht[p]=(int)nxt.size();nxt.push_back(ch[i]);break;}
        if(nxt[j].mask==ch[i].mask&&nxt[j].x==ch[i].x){if(ch[i].key>nxt[j].key)nxt[j]=ch[i];break;}
        p=(p+1)&(hs-1);}
    }
    if((int)nxt.size()>W){nth_element(nxt.begin(),nxt.begin()+W,nxt.end(),[](const St&a,const St&b){return a.key>b.key;});nxt.resize(W);}
    for(int i=0;i<(int)nxt.size();i++){hp[(size_t)k*W+i]=nxt[i].par;ha[(size_t)k*W+i]=nxt[i].x;}
    cur.swap(nxt);
  }
  int bi=-1;double bk=-1e300;for(int i=0;i<(int)cur.size();i++)if(cur[i].viol==0&&cur[i].key>bk){bk=cur[i].key;bi=i;}
  if(bi<0){outKey=-1e300;return {};}
  outKey=bk;
  if(bk<=key0+1e-12){outKey=key0;return P;}
  vector<int>ord(n);int idx=bi;for(int k=n-1;k>=0;k--){ord[k]=ha[(size_t)k*W+idx];idx=hp[(size_t)k*W+idx];}
  return ord;
}
// driver: calibrate with a small pass, then spend the rest; optionally re-centre on improvement.
static std::vector<int> icbRun(int n,long long L0,long long B,double Q,const std::vector<long long>&o,const std::vector<long long>&pin,
  const std::vector<long long>&pout,const std::vector<std::vector<double>>&S0,const std::vector<std::vector<double>>&R0,
  const std::vector<std::vector<int>>&in,const std::vector<int>&l,const std::vector<int>&r,std::vector<int>P,int d,int np,int Wmax,
  const std::function<double()>&el,double deadline){
  using namespace std;
  vector<double>S((size_t)n*n),R((size_t)n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){S[(size_t)a*n+b]=S0[a][b];R[(size_t)a*n+b]=R0[a][b];}
  const double t0=el();double key;
  int W=32;double tp=el();
  vector<int>q=icbPass(n,L0,B,Q,o,pin,pout,S.data(),R.data(),in,l,r,P,d,W,el,deadline,key);
  double k0=-1e300;
  {double G=0,E=0;long long C=0,tok=L0;for(int k=0;k<n;k++){int u=P[k];C+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){G+=S0[P[k-1]][u];E+=R0[P[k-1]][u];}}k0=log(Q+G)-(double)C/B-.002*E;}
  icbStat.s0=k0;double best=k0;icbStat.passes=1;
  if(!q.empty()&&key>best+1e-12){best=key;P=q;icbStat.improved++;}
  double tPer=max(1e-6,(el()-tp)/W);
  for(int ps=0;ps<np;ps++){
    double rem=deadline-el();if(rem<=0)break;
    int Wn=(int)min<double>(Wmax,rem/(np-ps)*0.85/tPer);if(Wn<W)break;
    tp=el();q=icbPass(n,L0,B,Q,o,pin,pout,S.data(),R.data(),in,l,r,P,d,Wn,el,deadline,key);icbStat.passes++;icbStat.W=Wn;
    if(q.empty())break;
    tPer=max(tPer*0.5,(el()-tp)/Wn);
    if(key>best+1e-12){best=key;P=q;icbStat.improved++;}
  }
  icbStat.s1=best;
#ifdef ICB_DBG
  fprintf(stderr,"DBG ok %lld\n",icbDbgOk);
#endif
icbStat.tBand=el()-t0;
  return P;
}
