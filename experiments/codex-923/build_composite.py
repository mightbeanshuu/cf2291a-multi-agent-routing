from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/orc/fbm.cpp').read_text()
s=s.replace('const int PASSES=(int)envd("FPASS",2);','const int PASSES=(int)envd("FPASS",2);const double DFR=envd("FDFR",1);const int DK=4;')
anchor=' // lookahead tables:'
insert=r'''
 vector<short> candO((size_t)n*n*DK,-1),candI((size_t)n*n*DK,-1);
 if(DFR!=0){
  for(int u=0;u<n;u++){
   vector<pair<double,int>> vo,vi;
   for(int x=n-1;x>=u;x--){
    int y=x+1;
    if(y<n&&y-u<=BAND){
     double reg=0;for(int k=u+1;k<y;k++)reg+=min(oR[k]*pR[u]-oR[u]*pR[k],oR[y]*pR[k]-oR[k]*pR[y]);
     vo.emplace_back(Wt[(size_t)u*n+y]-KAP*reg/Bd,y);
     vi.emplace_back(Wt[(size_t)y*n+u]-KAP*(reg+oR[y]*pR[u]-oR[u]*pR[y])/Bd,y);
     sort(vo.rbegin(),vo.rend());sort(vi.rbegin(),vi.rend());if((int)vo.size()>DK)vo.pop_back();if((int)vi.size()>DK)vi.pop_back();
    }
    for(int j=0;j<(int)vo.size();j++)candO[((size_t)u*n+x)*DK+j]=vo[j].second;
    for(int j=0;j<(int)vi.size();j++)candI[((size_t)u*n+x)*DK+j]=vi[j].second;
   }
  }
 }
'''
assert s.count(anchor)==1;s=s.replace(anchor,insert+anchor)
a='   t.sc=(double)k.sc-invB*BR*br;}'
b=r'''
   t.sc=(double)k.sc-invB*BR*br;
   if(DFR!=0&&x+1<n){
    const int nf=t.nf;double po[MAXF+1],pp[MAXF+1];po[0]=pp[0]=0;
    for(int j=0;j<nf;j++){po[j+1]=po[j]+t.f[j].O;pp[j+1]=pp[j]+t.f[j].P;}
    double oldH=0,newH=0;
    for(int j=0;j<nf;j++){
     const Fr&f=t.f[j];oldH+=HO(f.t,x)+HI(f.h,x);
     auto mergeCost=[&](int y,bool incoming){
      const double oy=oR[y],py=pR[y],O2=f.O+oy,P2=f.P+py;
      int lo=0,hi=nf;while(lo<hi){int mid=(lo+hi)/2;if((double)t.f[mid].O*P2<O2*t.f[mid].P)lo=mid+1;else hi=mid;}int qf=lo;
      lo=x+1;hi=n;while(lo<hi){int mid=(lo+hi)/2;if(oR[mid]*P2<O2*pR[mid])lo=mid+1;else hi=mid;}int qy=lo;
      double beforeO=po[qf]+cO[qy]-cO[x+1]-(j<qf?f.O:0)-(y<qy?oy:0);
      double afterP=pp[nf]-pp[qf]+cP[n]-cP[qy]-(j>=qf?f.P:0)-(y>=qy?py:0);
      double oldF=f.O*(pp[nf]-pp[j+1]+cP[n]-cP[x+1])+f.P*po[j];
      double oldY=oy*(cP[n]-cP[y+1])+py*(po[nf]+cO[y]-cO[x+1]);
      double internal=incoming?oy*f.P:(double)f.O*py;
      double delta=internal-oldF-oldY+(double)f.O*py+beforeO*P2+O2*afterP;
      return max(0.,delta);
     };
     double bo=-1e9,bi=-1e9;
     for(int a=-1;a<DK;a++){
      int yo=a<0?x+1:candO[((size_t)f.t*n+x)*DK+a];
      int yi=a<0?x+1:candI[((size_t)f.h*n+x)*DK+a];
      if(yo>=0)bo=max(bo,(double)Wt[(size_t)f.t*n+yo]-KAP*mergeCost(yo,false)/Bd);
      if(yi>=0)bi=max(bi,(double)Wt[(size_t)yi*n+f.h]-KAP*mergeCost(yi,true)/Bd);
     }
     newH+=bo+bi-2*PHI*alpha*100/max(1e-9,HT);
    }
    t.sc+=DFR*HT*(newH-oldH);
   }
  }'''
assert s.count(a)==1;s=s.replace(a,b)
(HERE/'composite.cpp').write_text(s)
