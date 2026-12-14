from pathlib import Path
H=Path(__file__).resolve().parent;s=(H/'control.cpp').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static double fbAuction=0;','static double mcSoft=0,mcTemp=10;'+ 'static double fbAuction=0;')
rep('const bool spIid=sparseGain&&!pathFam;','const bool spIid=sparseGain&&!pathFam;mcSoft=spIid&&getenv("MC_SOFT")?atof(getenv("MC_SOFT")):0;mcTemp=getenv("MC_TEMP")?atof(getenv("MC_TEMP")):10;')
rep('auto buildRev=[&]',r'''
const bool soft=inc&&mcSoft!=0&&fbRd<7;
const double et=alpha*mcTemp;
vector<float>eMass;vector<double>eSum,eProposal,eBase;vector<vector<pair<int,float>>>eRev;
if(soft){
eMass.assign((size_t)2*W*n,0);eSum.assign(2*W,0);eBase.assign(n,0);eRev.resize(n);
for(int x=0;x<n;x++){
 double top=hOC[(size_t)x*HK]>=0?hOV[(size_t)x*HK]:hOF[x];eBase[x]=top;
 float mass=exp((hOF[x]-top)/et);
 for(int j=0;j<HK;j++){int y=hOC[(size_t)x*HK+j];if(y<0)break;float v=exp((hOV[(size_t)x*HK+j]-top)/et);mass+=v;eRev[y].push_back({x,v});}
 eMass[x]=mass;eSum[0]+=top+et*log(mass);
}
}
auto buildRev=[&]''')
rep('uniq.clear();',r'''
if(soft&&k+1<n){
 if(eProposal.size()<P)eProposal.resize(P);
 for(int id:sel){const FBQ q=fbQ(props[id]);const St&s=cur[q.parent];const float*ms=eMass.data()+(size_t)s.hist*n;
 double h=eSum[s.hist]-eBase[q.t]-et*log(max(1e-20f,ms[q.t]));
 for(auto [x,v]:eRev[q.t])if(!((s.pl[x>>6]>>(x&63))&1)){double m=max(1e-20f,ms[x]);h+=et*log(max(1e-20,m-v)/m);}
 double iv=hV[(size_t)q.t*H1+fbNx(s.pl,hIC.data()+(size_t)q.t*HK,0,HK)];
 double old=xD[s.hist*2+1]-xF[(size_t)s.hist*n+q.t]*X.q+iv;
 eProposal[id]=h;pm[id]+=fbHT*mcSoft*(h-old);
 }
}
uniq.clear();''')
rep('}fbUpd(X,c.pl,t,lo,d);\n}}',r'''}fbUpd(X,c.pl,t,lo,d);
}
if(soft){float*ms=eMass.data()+z*n;if(!own)memcpy(ms,eMass.data()+z0*n,n*sizeof(float));
for(auto [x,v]:eRev[t])if(!((c.pl[x>>6]>>(x&63))&1))ms[x]=max(1e-20f,ms[x]-v);
eSum[z]=eProposal[id];
#ifdef SOFT_AUDIT
if((k%37)==0){double total=0;for(int x=0;x<n;x++)if(!((c.pl[x>>6]>>(x&63))&1)){double mass=exp((hOF[x]-eBase[x])/et);for(int y=0;y<n;y++)if(!((c.pl[y>>6]>>(y&63))&1))for(auto [xx,v]:eRev[y])if(xx==x)mass+=v;
if(fabs(mass-ms[x])>2e-5){fprintf(stderr,"mass mismatch %.9g %.9g\n",mass,ms[x]);abort();}total+=eBase[x]+et*log(mass);}
if(fabs(total-eSum[z])>2e-5){fprintf(stderr,"sum mismatch %.9g %.9g\n",total,eSum[z]);abort();}}
#endif
}
}''')
(H/'soft.cpp').write_text(s)
s=(H/'pilot.py').read_text().replace("H/'rank'","H/'soft'").replace("MC_WEIGHT=weight","MC_SOFT=weight,MC_TEMP=a.temp").replace("default='rank-pilot'","default='soft-pilot'")
s=s.replace("a=ap.parse_args()","ap.add_argument('--temp',default='10');a=ap.parse_args()")
(H/'pilot_soft.py').write_text(s)
