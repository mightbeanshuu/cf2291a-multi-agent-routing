  // Reassign separated positions jointly. Fixed agents retain their positions,
  // so their edges are unary and order cost depends only on the assigned subset.
  p=found?best:minP;cur=eval(p);refresh(0,n-1);
  if(found&&n>=12&&holeSeconds>0){
   constexpr int HK=12, HM=1<<HK;
   vector<double> hd(HM);vector<ll> hs(HM);vector<int> hp(HM);
   while(elapsed()<limit-.08){
    int H[HK],A[HK],K=0;int seed=rb(n),kind=rb(4),span=20+rb(min(n,120));
    H[K++]=seed;
    auto addHole=[&](int h){if(h<0||h>=n||K==HK)return false;
     for(int i=0;i<K;i++)if(abs(H[i]-h)<2)return false;
     H[K++]=h;return true;};
    if(kind==0){
     // Include promising edge partners for selected slots, then fill the rest.
     for(int i=0;i<K&&K<HK;i++){
      int h=H[i],pre=at(h-1);
      if(pre<0)continue;
      for(int t=0;t<3;t++)addHole(positions[neighbors[pre][rb(min(n,20))]]);
     }
    }
    for(int t=0;t<240&&K<HK;t++){
     int h=kind==1?int(rb(n)):seed+int(rb(2*span+1))-span;
     addHole(h);
    }
    if(K<3)continue;
    sort(H,H+K);int local[500];fill(local,local+n,-1);
    for(int i=0;i<K;i++){A[i]=p[H[i]];local[A[i]]=i;}
    unsigned need[HK]={},allow[HK]={};
    double unary[HK][HK],ip[HK];ll baseT[HK],fixedAfter[HK];
    for(int c=0;c<K;c++){
     baseT[c]=L+prefixO[H[c]];fixedAfter[c]=prefixP[n]-prefixP[H[c]+1];
     for(int d=0;d<c;d++)baseT[c]-=o[A[d]];
     for(int d=c+1;d<K;d++)fixedAfter[c]-=pin[A[d]];
    }
    double alpha=1./max(1e-100,Q+cur.g);
    double lambda=holeTrials%4==3?LAMC:1.;
    for(int x=0;x<K;x++){
     int a=A[x];ip[x]=lambda*double(pin[a])/B;
     for(int u:in[a])if(local[u]>=0)need[x]|=1u<<local[u];
     for(int c=0;c<K;c++){
      int h=H[c];bool ok=l[a]<=h&&h<=r[a];
      for(int u:in[a])if(local[u]<0&&positions[u]>=h)ok=false;
      for(int u:out[a])if(local[u]<0&&positions[u]<=h)ok=false;
      if(ok)allow[c]|=1u<<x;
      unary[c][x]=alpha*(s(at(h-1),a)+s(a,at(h+1)))-.002*(rr(at(h-1),a)+rr(a,at(h+1)))
       -lambda*(double(pin[a])*baseT[c]+double(o[a])*fixedAfter[c])/B;
     }
    }
    int count=1<<K;fill(hd.begin(),hd.begin()+count,-1e300);hd[0]=0;hs[0]=0;
    for(int mask=1;mask<count;mask++){int x=__builtin_ctz(unsigned(mask));hs[mask]=hs[mask&(mask-1)]+o[A[x]];}
    for(int mask=0;mask<count-1;mask++){
     if(hd[mask]<-1e290)continue;
     int c=__builtin_popcount(unsigned(mask));
     for(unsigned rem=allow[c]&~unsigned(mask);rem;rem&=rem-1){
      int x=__builtin_ctz(rem);if((need[x]&mask)!=need[x])continue;
      int next=mask|(1<<x);double v=hd[mask]+unary[c][x]-ip[x]*hs[mask];
      if(v>hd[next]){hd[next]=v;hp[next]=x;}
     }
    }
    holeTrials++;if(hd[count-1]<-1e290)continue;
    vector<int> candidate=p;int mask=count-1;bool same=true;
    for(int c=K-1;c>=0;c--){int x=hp[mask];candidate[H[c]]=A[x];same&=A[x]==p[H[c]];mask^=1<<x;}
    if(same)continue;Eval z=eval(candidate);
#ifdef LOCAL_CHECK
    vector<int> ps(n);for(int i=0;i<n;i++)ps[candidate[i]]=i;
    for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])abort();for(int v:out[u])if(ps[u]>=ps[v])abort();}
    // Subset objective difference equals the full-route linear objective difference.
    double oldValue=0;ll tokenSum=0;for(int c=0;c<K;c++){oldValue+=unary[c][c]-ip[c]*tokenSum;tokenSum+=o[A[c]];}
    double exactDelta=alpha*(z.g-cur.g)-.002*(z.e-cur.e)-lambda*double(z.c-cur.c)/B;
    if(abs(hd[count-1]-oldValue-exactDelta)>1e-7){cerr<<"hole objective mismatch\n";abort();}
#endif
    if(z.c<=B&&score(z)>score(cur)+1e-12){p=candidate;cur=z;refresh(0,n-1);holeGains++;remember();}
   }
  }
