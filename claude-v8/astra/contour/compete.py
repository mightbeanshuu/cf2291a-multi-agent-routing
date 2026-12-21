# Demand-capacity pricing at each refresh. Reweight the IN-list by a staggered auction on sources.
# Normalize the opposing OUT-list so it uses residual values in the same units as the IN-list.
before('bool sprint=false;',r'''
float bias=getenv("BIAS")?atof(getenv("BIAS")):.5;
float roundCost=getenv("BIDS")?atof(getenv("BIDS")):.67;
float target=getenv("TARGET")?atof(getenv("TARGET")):0;
bool useBid=awake&&YU>0;
vector<float> baseV,baseF;vector<short> baseI;
''')
before('if(ds&&k&&k%fbAG==0&&YU>0){','if(useBid&&k%fbAG==0&&k){hV=baseV;hIC=baseI;hOF=baseF;}')
before('if(inc&&(k==0||(YU>0&&k%fbAG==0))){',r'''
if(useBid&&k%fbAG==0){
 baseV=hV;baseI=hIC;baseF=hOF;
 float d[512]={},ld[512],sd[512],incBid[512],loss[512];
 for(int it=0;it<3;it++){
  fill(incBid,incBid+n,0.f);
  for(int j=0;j<6;j++){
   auto &s=Y4[j*Y4.size()/6];fill(ld,ld+n,0.f);fill(sd,sd+n,0.f);
   for(int x=s.YK;x<n;x++)if(!placed(s,x)){
    float v1=hV[x*H1+HK],v2=v1;int q=-1;
    for(int z=0;z<HK;z++){
     int a=hIC[x*HK+z];if(a<0)break;if(placed(s,a))continue;
     float p=hV[x*H1+z]-d[a];
     if(p>v1){v2=v1;v1=p;q=a;}else v2=max(v2,p);
    }
    if(q<0)continue;
    float b=v1-v2;if(b>ld[q]){sd[q]=ld[q];ld[q]=b;}else sd[q]=max(sd[q],b);
   }
   for(int x=0;x<n;x++)incBid[x]+=roundCost*sd[x]/6;
  }
  for(int x=0;x<n;x++)d[x]+=incBid[x];
 }
 for(int x=0;x<n;x++){
  for(int z=0;z<HK;z++){
   int a=baseI[x*HK+z];if(a<0)break;
   float v=baseV[x*H1+z]+bias*((1-target)*d[x]-d[a]);int h=z;
   while(h&&hV[x*H1+h-1]<v){hV[x*H1+h]=hV[x*H1+h-1];hIC[x*HK+h]=hIC[x*HK+h-1];--h;}
   hV[x*H1+h]=v;hIC[x*HK+h]=a;
  }
  hV[x*H1+HK]+=bias*(1-target)*d[x];
  Y9[x]+=bias*target*d[x];
 }
}
''')
sub('if(k==0||ds)buildRev','if(k==0||ds||useBid)buildRev')
