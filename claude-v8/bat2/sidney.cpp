// sidney.cpp: regret-priority Sidney chain contraction construction (Gemini #6).
// usage: sidney INSTANCE OUT     env: SD_THETA (baseline weight, .5), SD_K (10 candidate successors), SD_REG (1 = regret priority, 0 = best value), SD_LAM (1 cost weight), SD_BK (3: baseline = k-th best link)
// Chains merge X->Y (X.last -> Y.first) with value alpha*w - base - lam*dCost/B, dCost = exact change of the Smith-optimal chain-order cost
// when X and Y become one chain at their composite ratio. Final order: chains by composite ratio, then feasibility repair.
#include "common.h"
int main(int argc,char**argv){
 readInst(argv[1]);
 const double TH=envd("SD_THETA",.5),LAM=envd("SD_LAM",1);const int K=(int)envd("SD_K",10),REG=(int)envd("SD_REG",1),BK=(int)envd("SD_BK",3);
 const double alpha=1.0/(Q+.9*100*(n-1));
 auto w=[&](int a,int b){return alpha*S[(size_t)a*n+b]-.002*R[(size_t)a*n+b];};
 vector<vector<int>> succ(n);vector<double> bOut(n),bIn(n);
 for(int a=0;a<n;a++){vector<int> c;for(int b=0;b<n;b++)if(b!=a)c.push_back(b);sort(c.begin(),c.end(),[&](int x,int y){return w(a,x)>w(a,y);});c.resize(min((int)c.size(),K));succ[a]=c;bOut[a]=w(a,c[min(BK,(int)c.size())-1]);}
 for(int b=0;b<n;b++){vector<double> v;for(int a=0;a<n;a++)if(a!=b)v.push_back(w(a,b));sort(v.rbegin(),v.rend());bIn[b]=v[min(BK,(int)v.size())-1];}
 // chains
 vector<int> cid(n),first(n),last(n);vector<long double> CO(n),CP(n);vector<vector<int>> mem(n);vector<char> alive(n,1);
 for(int i=0;i<n;i++){cid[i]=i;first[i]=last[i]=i;CO[i]=o[i];CP[i]=pin[i];mem[i]={i};}
 int merges=0;
 while(true){
  vector<int> ord;for(int c=0;c<n;c++)if(alive[c])ord.push_back(c);
  sort(ord.begin(),ord.end(),[&](int a,int b){long double x=CO[a]*CP[b],y=CO[b]*CP[a];return x!=y?x<y:a<b;});
  int M=ord.size();vector<int> ix(n,-1);for(int i=0;i<M;i++)ix[ord[i]]=i;
  vector<long double> pO(M+1,0),pP(M+1,0);for(int i=0;i<M;i++){pO[i+1]=pO[i]+CO[ord[i]];pP[i+1]=pP[i]+CP[ord[i]];}
  auto dcost=[&](int X,int Y)->long double{long double OX=CO[X],PX=CP[X],OY=CO[Y],PY=CP[Y],OC=OX+OY,PC=PX+PY;int a=ix[X],b=ix[Y];
   int lo=min(a,b)+1,hi=max(a,b); // Zs in [lo,hi)
   // split: first index in [lo,hi) with ratio >= composite
   int L=lo,H=hi;while(L<H){int md=(L+H)/2;int z=ord[md];if(CO[z]*PC<OC*CP[z])L=md+1;else H=md;}
   long double so1=pO[L]-pO[lo],sp1=pP[L]-pP[lo],so2=pO[hi]-pO[L],sp2=pP[hi]-pP[L];
   if(a<b) return (so1*PX-OX*sp1)+(OY*sp2-so2*PY);
   return (OX*PY-OY*PX)+(so1*PY-OY*sp1)+(OX*sp2-so2*PX);};
  vector<int> pS(M+1,0);for(int i=0;i<M;i++)pS[i+1]=pS[i]+(int)mem[ord[i]].size();
  auto viol=[&](const vector<int>&mm,int p0){int v=0;for(int i=0;i<(int)mm.size();i++){int p=p0+i;v+=max(0,l[mm[i]]-p)+max(0,p-r[mm[i]]);}return v;};
  auto mergeViol=[&](int X,int Y){long double OC=CO[X]+CO[Y],PC=CP[X]+CP[Y];int L=0,H=M;while(L<H){int md=(L+H)/2;int z=ord[md];if(CO[z]*PC<OC*CP[z])L=md+1;else H=md;}
   int p0=pS[L];if(ix[X]<L)p0-=mem[X].size();if(ix[Y]<L)p0-=mem[Y].size();vector<int> mm=mem[X];mm.insert(mm.end(),mem[Y].begin(),mem[Y].end());
   return viol(mm,p0)-viol(mem[X],pS[ix[X]])-viol(mem[Y],pS[ix[Y]]);};
  const int WT=(int)envd("SD_WTOL",0);const bool WCHK=envd("SD_WIN",1)>0;
  int bestX=-1,bestY=-1;double bestP=-1e300;
  for(int X:ord){int a=last[X];double v1=-1e300,v2=-1e300;int y1=-1;
   for(int b:succ[a]){int Y=cid[b];if(Y==X||first[Y]!=b)continue;if(WCHK&&mergeViol(X,Y)>WT)continue;
    bool bad=false;for(int u:mem[X]){for(int p:in_[u])if(cid[p]==Y){bad=true;break;}if(bad)break;}if(bad)continue;
    double v=w(a,b)-TH*.5*(bOut[a]+bIn[b])-LAM*(double)(dcost(X,Y)/(long double)B);
    if(v>v1){v2=v1;v1=v;y1=Y;}else if(v>v2)v2=v;}
   if(y1<0||v1<=0)continue;double pr=REG?(v1-max(0.,v2)):v1;if(pr>bestP){bestP=pr;bestX=X;bestY=y1;}}
  if(bestX<0)break;
  // merge bestY into bestX
  int X=bestX,Y=bestY;for(int u:mem[Y]){mem[X].push_back(u);cid[u]=X;}mem[Y].clear();alive[Y]=0;last[X]=last[Y];CO[X]+=CO[Y];CP[X]+=CP[Y];merges++;
 }
 vector<int> ord;for(int c=0;c<n;c++)if(alive[c])ord.push_back(c);
 sort(ord.begin(),ord.end(),[&](int a,int b){long double x=CO[a]*CP[b],y=CO[b]*CP[a];return x!=y?x<y:a<b;});
 vector<int> prio;for(int c:ord)for(int u:mem[c])prio.push_back(u);
 Ev z0=evalo(prio);
 vector<int> res=repairOrder(prio);Ev z=evalo(res);
 {ll tok=L0,c=0;double g=0;for(int k=0;k<n;k++){int u=prio[k];c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k)g+=S[(size_t)prio[k-1]*n+u];}fprintf(stderr,"rawG/link=%.2f rawcost/B=%.4f ",g/(n-1),(double)c/B);}fprintf(stderr,"chains=%d merges=%d raw: why=%d score=%.4f | repaired why=%d score=%.4f cost/B=%.4f G/link=%.2f\n",(int)ord.size(),merges,z0.why,scv(z0),z.why,scv(z),(double)z.c/B,z.g/max(1,n-1));
 writeOrder(argv[2],res);
}
