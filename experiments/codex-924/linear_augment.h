static vector<vector<pair<short,double>>> apEdges;
static vector<double> apFallback;
static double sparseAugment(double*u,double*v,short*RM,short*CM,int r1){
 g_aug++;scn.clear();double vmax=-1e300;int na=0;
 for(int c:cols){vmax=max(vmax,v[c]);act[na++]=c;dcol[c]=1e300;usedc[c]=0;}
 double hd=1e300;int hp=-1;bool hubUsed=false;
 auto row=[&](int i,double base,int from){
   for(auto [c,co]:apEdges[i])if(CM[c]!=-2&&!usedc[c]){
      double nd=base+max(0.,co-u[i]-v[c]);if(nd<dcol[c]){dcol[c]=nd;way[c]=from;}
   }
   double nd=base+max(0.,apFallback[i]-u[i]-vmax);if(!hubUsed&&nd<hd){hd=nd;hp=from;}
 };
 row(r1,0,-1);int target=-1;double D=0;
 while(na){
   double d=1e300;int bi=-1;
   for(int j=0;j<na;j++){int c=act[j];if(dcol[c]<d){d=dcol[c];bi=j;}}
   if(!hubUsed&&hd<d){hubUsed=true;
      for(int j=0;j<na;j++){int c=act[j];double nd=hd+vmax-v[c];if(nd<dcol[c]){dcol[c]=nd;way[c]=hp;}}
      continue;
   }
   if(bi<0)break;int c=act[bi];act[bi]=act[--na];g_steps++;
   if(CM[c]<0){target=c;D=d;break;}
   usedc[c]=1;scn.push_back(c);row(CM[c],d,c);
 }
 if(target<0)return 1e300;
 for(int c:scn){double d=D-dcol[c];u[CM[c]]+=d;v[c]-=d;}u[r1]+=D;
 for(int j=target;;){int p=way[j];if(p<0){CM[j]=r1;RM[r1]=j;break;}CM[j]=CM[p];RM[CM[j]]=j;j=p;}
#ifdef SPARSE_AUDIT
 static int calls=0;if((++calls%127)==0){
   for(int c:cols)if(CM[c]>=0){int i=CM[c];if(abs(cost[(size_t)i*MM+c]-u[i]-v[c])>1e-6)abort();
      for(int j:cols)if(cost[(size_t)i*MM+j]-u[i]-v[j]<-1e-6)abort();}
 }
#endif
 return D;
}
