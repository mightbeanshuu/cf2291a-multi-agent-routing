from pathlib import Path
H=Path(__file__).resolve().parent
s=(H/'base.cpp').read_text()
# Use the same current engine without the preliminary-input settings table.
a='for(auto&e:HV)if(e[0]==ky)';assert s.count(a)==1;s=s.replace(a,'for(auto&e:HV)if(false&&e[0]==ky)')
a='return max(processCpuSeconds()-cpu0,wall*limit/wallCap);';assert s.count(a)==1;s=s.replace(a,'return (getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1)*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
(H/'control.cpp').write_text(s)
a='uniq.clear();';assert s.count(a)==1
# Capture after deduplication, before actual final prune.
a='}}nxt.clear();';assert s.count(a)==1
capture=r'''
}}
if(inc&&fbRd<7&&getenv("MC_OUT")&&k+1<n){
 bool hit=false;for(int d:{1,3,5,7,9,11,13,14})if(k+1==n*d/16)hit=true;
 if(hit&&uniq.size()>20){
 FILE*f=fopen(getenv("MC_OUT"),"a");
 vector<int> ids=uniq;sort(ids.begin(),ids.end(),[&](int a,int b){return pm[a]>pm[b];});
 int center=min(We,(int)ids.size()-1);int count=16;
 for(int ix=0;ix<count;ix++){
 int rank=max(0,min((int)ids.size()-1,center+(ix-count/2)*max(1,We/40)));
 int id=ids[rank];const FBQ qq=fbQ(props[id]);const St&ps=cur[qq.parent];
 uint64_t pl[8];memcpy(pl,ps.pl,sizeof pl);pl[qq.t>>6]|=1ULL<<(qq.t&63);
 vector<short> G(n);double hd[2];fbFull(X,pl,ps.minRank,G.data(),hd);
 vector<int>U;double g1=0,g2=0,g3=0,gn=0,glo=0,ghi=0,urg=0;
 for(int t=0;t<n;t++)if(!((pl[t>>6]>>(t&63))&1)){
 U.push_back(t);double v=G[t]*X.q;g1+=v;g2+=v*v;g3+=v*v*v;gn+=fabs(v);glo+=min(0.,v);ghi=max(ghi,v);urg+=1./max(1,rR[t]-k);
 }
 int M=U.size(),N=M+1;double al=alpha;
 const vector<float>& ww=steer?W0:Wt;
 vector<double>C(N*N,0);for(int i=0;i<N;i++){int a=i?U[i-1]:qq.t;for(int j=0;j<M;j++){int b=U[j];bool ok=a!=b&&adjacency[(size_t)a*n+b]&&lR[a]+1<=rR[b]&&rR[a]+1>=lR[b];C[i*N+j]=ok?-ww[(size_t)a*n+b]:100.;}}
 vector<double>u(N+1),v(N+1),mv(N+1);vector<int>pp(N+1),way(N+1);vector<char>us(N+1);
 for(int i=1;i<=N;i++){pp[0]=i;int j0=0;fill(mv.begin(),mv.end(),1e18);fill(us.begin(),us.end(),0);
 do{us[j0]=1;int i0=pp[j0],j1=0;double dt=1e18;for(int j=1;j<=N;j++)if(!us[j]){double cv=C[(i0-1)*N+j-1]-u[i0]-v[j];if(cv<mv[j]){mv[j]=cv;way[j]=j0;}if(mv[j]<dt){dt=mv[j];j1=j;}}
 for(int j=0;j<=N;j++)if(us[j]){u[pp[j]]+=dt;v[j]-=dt;}else mv[j]-=dt;j0=j1;}while(pp[j0]);
 do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
 double assignment=v[0];
 vector<int>pre(k+1);pre[k]=qq.t;int idx=qq.parent;for(int d=k-1;d>=0;d--){pre[d]=ha[(size_t)d*W+idx];idx=hp[(size_t)d*W+idx];}
 double pv=0;for(int d=1;d<=k;d++)pv+=ww[(size_t)pre[d-1]*n+pre[d]];
 double cost=(ps.cost+pr[id])/(double)I.B;
 double realpv=pv;double incv=hV[(size_t)qq.t*H1+fbNx(ps.pl,hIC.data()+(size_t)qq.t*HK,0,HK)];
double ai=xD[ps.hist*2]-incv,ao=xD[ps.hist*2+1]-xF[(size_t)ps.hist*n+qq.t]*X.q+incv;
pv=ps.val+(ps.last>=0?Wt[(size_t)ps.last*n+qq.t]:0);
hd[0]=ai;hd[1]=ao;
fprintf(f,"{\"depth\":%d,\"n\":%d,\"round\":%d,\"rank\":%d,\"width\":%d,\"features\":[%.12g,%.12g,%.12g,%.12g,%.12g,%.12g,%.12g,%.12g,%.12g,%.12g,%.12g],\"label\":%.12g,\"assignment\":%.12g,\"prefix\":[",k+1,n,fbRd,rank,We,pm[id]+pOff,pv,-cost,hd[0],hd[1],g1,g2/alpha,g3/(alpha*alpha),gn,glo,urg,realpv-cost+assignment,assignment);
 for(int d=0;d<=k;d++)fprintf(f,"%s%d",d?",":"",sm[pre[d]]);fprintf(f,"]}\n");
 }
 fclose(f);
 }
}
nxt.clear();'''
s=s.replace(a,capture)
# Offline capture can exceed official time; fixed width exits through normal pinned take.
s=s.replace('if((!prM||fbClock()>4.62)&&timeUp())','if(!getenv("MC_OUT")&&(!prM||fbClock()>4.62)&&timeUp())')
s=s.replace('if(prM&&!sprint&&(k&7)==0)', 'if(!getenv("MC_OUT")&&prM&&!sprint&&(k&7)==0)')
(H/'capture.cpp').write_text(s)
print('built source')
