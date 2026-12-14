from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/orc/fbm.cpp').read_text()
anchor=' // lookahead tables:'
assert s.count(anchor)==1
insert=r'''
 vector<double> priceIn(n+1),priceOut(n+1);
 const double APS=envd("FAPS",1);
 if(APS!=0){
  int nn=n+1;vector<double> C((size_t)nn*nn,0);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++){
   if(a==b||abs(a-b)>BAND){C[(size_t)a*nn+b]=10;continue;}
   int lo=min(a,b),hi=max(a,b);double reg=a>b?oR[a]*pR[b]-oR[b]*pR[a]:0;
   for(int r=lo+1;r<hi;r++)reg+=min(oR[r]*pR[lo]-oR[lo]*pR[r],oR[hi]*pR[r]-oR[r]*pR[hi]);
   C[(size_t)a*nn+b]=-(double)Wt[(size_t)a*n+b]+KAP*reg/Bd;
  }
  C[(size_t)n*nn+n]=10;
  vector<double> u(nn+1),v(nn+1);vector<int> p(nn+1),way(nn+1);
  for(int a=1;a<=nn;a++){
   p[0]=a;int j0=0;vector<double> mv(nn+1,1e30);vector<char> used(nn+1);
   do{used[j0]=1;int i0=p[j0],j1=0;double delta=1e30;
    for(int j=1;j<=nn;j++)if(!used[j]){double z=C[(size_t)(i0-1)*nn+j-1]-u[i0]-v[j];if(z<mv[j]){mv[j]=z;way[j]=j0;}if(mv[j]<delta){delta=mv[j];j1=j;}}
    for(int j=0;j<=nn;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else mv[j]-=delta;
    j0=j1;
   }while(p[j0]);
   do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);
  }
  for(int i=0;i<nn;i++){priceOut[i]=-APS*u[i+1];priceIn[i]=-APS*v[i+1];}
 }
'''
s=s.replace(anchor,insert+anchor,1)
a='a1[k]=Wt[(size_t)u*n+v]-KAP*sf/Bd;a2[k]=Wt[(size_t)v*n+u]-KAP*sb/Bd;'
b='a1[k]=Wt[(size_t)u*n+v]-KAP*sf/Bd-priceIn[v];a2[k]=Wt[(size_t)v*n+u]-KAP*sb/Bd-priceOut[v];'
assert s.count(a)==1;s=s.replace(a,b)
a='for(auto&v:hO)v-=(float)(PHI*alpha*100/max(1e-9,HT));'
b='if(APS!=0){for(auto&v:hO)v=max(v,(float)-priceIn[n]);for(auto&v:hI)v=max(v,(float)-priceOut[n]);}\n'+a
assert s.count(a)==1;s=s.replace(a,b)
(HERE/'priced.cpp').write_text(s)
