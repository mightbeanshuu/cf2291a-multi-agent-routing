# Compute residual objectives and state features on complete saved paths.
before('double t1=elapsed();double s1=take',r'''
if(getenv("HISTORIES")){
 YU=1;fbHG=FBHG10;fbHM=4;Yw=YY?FBHBSP0:FBHB10;Yy=0;
 Yc(FI,1,n,n,0,1.3,Gest,[](){return false;});
 exit(0);
}
''')
before('bool sprint=false;',r'''
if(getenv("HISTORIES")){
if(!awake)exit(7);
char path[1024];FILE* index=fopen(getenv("HISTORIES"),"r");
vector<double> cdf(n*n),ld(n*n),rd(n*n);
for(int t=0;t<n;t++){
 int a=sm[t];
 double x=0,y=0,z=0;
 for(int k=n-1;k>=0;k--){
 cdf[t*n+k]=x+=DP[a][k];ld[t*n+k]=y+=DL[a][k]*DL[a][k];rd[t*n+k]=z+=DR[a][k]*DR[a][k];
 }
}
int id=0;
while(fscanf(index,"%1023s",path)==1){
 FILE*f=fopen(path,"r");if(!f)exit(5);
 vector<int> ord(n),pos(n);int ii=0;
 for(int &t:ord){if(fscanf(f,"%d",&t)!=1)exit(6);t=rk[t-1];pos[t]=ii++;}fclose(f);
 vector<double> suffix(n+1),drift(n+1),paid(n+1);
 for(int k=n-1;k>=0;k--){
 int i=ord[k],e=(k?ord[k-1]*n+i:0);
 double reg=0;
 for(int t=0;t<i;t++)if(pos[t]>k)reg+=(oR[i]*pR[t]-pR[i]*oR[t])/(Y6*I.B);
 suffix[k]=suffix[k+1]+(k?W0[e]/Y6:0)-reg;
 }
 for(int k=1;k<n;k++){
 int i=ord[k],e=ord[k-1]*n+i;
 drift[k+1]=drift[k]+(Wt[e]-W0[e])/Y6;
 double reg=0;
 for(int t=0;t<i;t++)if(pos[t]>k)reg+=(oR[i]*pR[t]-pR[i]*oR[t])/(Y6*I.B);
 paid[k+1]=paid[k]+reg;
 }
 for(int k=4;k<n-4;k+=4){
 double F[32]={};int prev=ord[k-1];F[0]=suffix[k];F[1]=drift[k];F[2]=paid[k];
 double demand[512]={},peak[512]={},maxBid[512]={};int supporters[512]={};
 for(int j=k;j<n;j++){
 int t=ord[j],a=sm[t];double i1=hIF[t]/Y6,i2=i1,u1=hOF[t]/Y6,u2=u1,mi=0,mo=0;
 int first=-1,c=0;
 for(int h=0;h<HK;h++){
 int y=hIC[t*HK+h];if(y<0)break;
 if(pos[y]<k-1)continue;
 double w=hIV[t*HK+h]/Y6;
 if(c==0){i1=w;first=y;}if(c==1)i2=w;
 mi+=exp((w-i1)/(gK0?10:6));++c;
 }
 if(first>=0){demand[first]+=i1-i2;peak[first]=max(peak[first],i1-i2);supporters[first]++;}
 c=0;
 for(int h=0;h<HK;h++){
 int y=hOC[t*HK+h];if(y<0)break;if(pos[y]<k)continue;
 double w=hOV[t*HK+h]/Y6;
 if(c==0)u1=w;if(c==1)u2=w;
 mo+=exp((w-u1)/(gK0?10:6));++c;
 }
 F[3]+=i1;F[4]+=u1;F[5]+=i1-i2;F[6]+=u1-u2;
 F[7]+=log(.2+mi);F[8]+=log(.2+mo);
 double age=(k-rankP[a])/(n*.10),tail=cdf[t*n+k];
 F[9]+=max(0.,age);F[10]+=1-tail;F[11]-=log(.01+tail);
 F[12]+=log((.01+ld[t*n+k])/(.01+tail));F[13]+=log((.01+rd[t*n+k])/(.01+tail));
 F[14]+=max(0.,1.-(rR[t]-k)/22.);
 F[15]+=exp(-(rR[t]-k)/5.);
 int miss=0;for(int u:(*I.preds)[a])miss+=pos[rk[u]]>=k;
 F[16]+=miss;F[17]+=miss>0;F[18]+=miss*(1-tail);
 F[19]+=(miss==0&&lR[t]<=k);
 F[20]+=max(0.,1.-(rR[t]-k)/22.)*(i1+u1-148.);
 F[21]+=max(0.,1.-(rR[t]-k)/22.)*(miss>0);
 F[22]+=max(0.f,rankP[a]-k)*(1-tail)/n;
 F[23]+=(1-tail)*(i1+u1-148.);
 }
 for(int j=k-1;j<n;j++){int t=ord[j];F[24]+=demand[t]-peak[t];F[25]+=supporters[t]==0;}
 double best=-200,can=-200;
 for(int h=0;h<HK;h++){
 int y=hOC[prev*HK+h];if(y<0)break;if(pos[y]<k)continue;
 double w=hOV[prev*HK+h]/Y6;best=max(best,w);
 if(lR[y]>k)continue;
 bool ok=true;for(int a:(*I.preds)[sm[y]])if(pos[rk[a]]>=k)ok=false;
 if(ok)can=max(can,w);
 }
 F[26]=max(20.,best);F[27]=max(-30.,can-best);
 printf("%d %d",id,k);
 for(int q=0;q<28;q++)printf(" %.9g",F[q]);
 puts("");
 }
 id++;
}
exit(0);
}
''')
