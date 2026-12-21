# For a,b unplaced, evaluate expected inversion cost conditioned on both surviving to k.
# Compute its gradient against the empirical remaining set at each auction.
before('bool sprint=false;',r'''
float regMix=getenv("RCW")?atof(getenv("RCW")):.44;
float lagFrac=getenv("LATE")?atof(getenv("LATE")):1;
bool pcost=awake&&YU>0&&W>300;
int strideC=((n+15)/16)*16;
vector<float> qPairs,cleanV;
if(pcost){
 int epochs=(n+fbAG-1)/fbAG;
 qPairs.resize((size_t)epochs*n*n);
 vector<float> dist(n*strideC),tail((n+1)*strideC);
 for(int i=0;i<n;i++)for(int j=n-1;j>=0;j--){
 int e=j*strideC+i;
 dist[e]=DP[sm[i]][j];
 tail[e]=tail[e+strideC]+dist[e];
 }
 for(int a=0;a<n;a++){
 float sum[512]={};
 for(int j=n-1;j>=0;j--){
 const float *prob=dist.data()+j*strideC;
 float t=tail[(j+1)*strideC+a]+.5f*prob[a];
 if(t>1e-10f)for(int b=a+1;b<n;b++)sum[b]+=prob[b]*t;
 if(j%fbAG==0){
 float* out=&qPairs[(j/fbAG*n+a)*n];
 const float* live=tail.data()+j*strideC;
 for(int b=a+1;b<n;b++){
 double z=(oR[b]*pR[a]-pR[b]*oR[a])*invB;
 float q=sum[b]/max(1e-12f,live[a]*live[b]);
 if(predB[b*WD+(a>>6)]>>(a&63)&1)q=0;
 if(predB[a*WD+(b>>6)]>>(b&63)&1)q=1;
 out[b]=z*q;
 }
 }
 }
 }
}
''')
before('if(ds&&k&&k%fbAG==0&&YU>0){','if(pcost&&k&&k%fbAG==0)hV=cleanV;')
before('X=mkX();',r'''
if(pcost){
 cleanV=hV;
 float live[512]={},tax[512]={};
 for(int i=0;i<n;i++){
 for(int j=0;j<16;j++)live[i]+=.0625f*!placed(Y4[j*Y4.size()/16],i);
 }
 for(int a=0;a<n;a++){
 float* row=&qPairs[(k/fbAG*n+a)*n];
 for(int b=a+1;b<n;b++){
 tax[a]+=live[b]*row[b]*lagFrac;
 tax[b]+=live[a]*row[b];
 }
 }
 for(int i=0;i<n;i++){
 float amount=regMix*clamp(tax[i],float(-25*Y6),float(40*Y6))/Yx;
 for(int j=0;j<H1;j++)hV[i*H1+j]-=amount;
 }
}
''')
