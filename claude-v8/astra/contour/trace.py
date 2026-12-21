# Replay a solved permutation as the sole surviving path. Export every legal next choice.
before('double t1=elapsed();double s1=take', r'''
if(getenv("REPLAY")){
 YU=1;fbHG=FBHG10;fbHM=4;Yw=YY?FBHBSP0:FBHB10;Yy=0;
 FILE*f=fopen(getenv("REPLAY"),"r");if(!f)exit(5);vector<int> p(n);
 for(int &x:p){if(fscanf(f,"%d",&x)!=1)exit(6);--x;}fclose(f);
 Yc(FI,1,n,n,0,1.3,eval(p).g,[](){return false;});
 exit(0);
}
''')
before('bool sprint=false;',r'''
vector<int> label(n);FILE*gt=fopen(getenv("REPLAY"),"r");
for(int &x:label){if(fscanf(gt,"%d",&x)!=1)exit(6);x=rk[x-1];}fclose(gt);
if(!awake)exit(7);
''')
sub('const bool hy=gK0&&YO>=0;', 'const bool hy=false;')
before('const size_t P=np;',r'''
const auto &state=Y4[0];
int prev=state.YO, correct=-1;
for(int j=0;j<int(np);j++){
 int t=props[j]&511;if(t==label[k])correct=j;
 if(prev<0||np<=1)continue;
 int a=sm[t], e=prev*n+t;
 double base=W0[e]/Y6,steer=(Wt[e]-W0[e])/Y6,reg=double(pr[j])/(Y6*I.B);
 int bi=fbNx(state.pl,&hIC[t*HK],0,HK);
 double ib=hV[t*H1+bi]/Y6,bid=Y9[t]/Y6,conf=xF[state.hist*n+t]*X.q/Y6-ib-bid;
 double future=0,future2=0,avail=-1e5,ad=-1e5,okval=-1e5;
 int cnt=0,okcnt=0;double z=0;
 for(int h=0;h<HK;h++){
  int y=hOC[t*HK+h];if(y<0)break;if(placed(state,y))continue;
  double est=hOV[t*HK+h]/Y6;
  if(cnt==0)future=est;
  if(cnt==1)future2=est;
  cnt++;
  if(lR[y]>k+1)continue;
  bool can=true;
  for(int v:(*I.preds)[sm[y]])if(v!=a&&!placed(state,rk[v]))can=false;
  if(!can)continue;
  okcnt++;
  avail=max(avail,est);
  double real=Wt[t*n+y]/Y6;
  ad=max(ad,real-.5*xF[state.hist*n+y]*X.q/Y6);
  okval=max(okval,real);
 }
 if(!cnt)future=hOF[t]/Y6;
 if(cnt<2)future2=hOF[t]/Y6;
 int ready=0,wait=0;double rush=0,urgent=0;
 for(int y=0;y<n;y++)if(!placed(state,y)){
  bool sees=false;int miss=0;
  for(int v:(*I.preds)[sm[y]]){if(v==a)sees=true;else if(!placed(state,rk[v]))miss++;}
  if(sees){
   wait++;if(!miss&&lR[y]<=k+1)ready++;
   rush+=exp(-max(0,rR[y]-k-1)/20.)/(1+miss);
   urgent+=exp(-max(0.f,rankP[sm[y]]-k)/(n*.08))/(1+miss);
  }
 }
 double T=0,R=0,L=0;
 for(int j=k;j<n;j++){T+=DP[a][j];R+=DR[a][j]*DR[a][j];L+=DL[a][j]*DL[a][j];}
 double age=(k-rankP[a])/(n*.10);
 double raw=YA[sm[prev]*n+a];
 double adj=0;
 for(int z=0;z<HK;z++){
 int y=hIC[t*HK+z];if(y>=0&&!placed(state,y))adj+=exp((hV[t*H1+z]/Y6-ib)/(gK0?9:5));
 }
 double vals[]={base,steer,-reg,-ib,-bid,-conf,fee[t]/Y6,raw,
 future, future-future2, max(-35.,avail-future),max(-35.,ad-.5*future),max(-35.,okval-future),double(okcnt),
 double(ready),double(wait),rush,urgent,age,max(age,0.),-log(.001+T),log((.002+R)/(.002+T)),log((.002+L)/(.002+T)),log(.5+adj),exp(-(rR[t]-k)/8.),exp(-(k-lR[t])/8.)};
 printf("%d %d %d",k,t==label[k],int(gK0!=0));
 for(double q:vals)printf(" %.6g",q);
 puts("");
}
if(correct<0){fprintf(stderr,"absent %d at %d\n",label[k],k);exit(4);}
pm[0]=pm[correct];pr[0]=pr[correct];props[0]=props[correct];np=1;
''')
