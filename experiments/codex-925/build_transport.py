from pathlib import Path
H=Path(__file__).resolve().parent;s=(H/'control.cpp').read_text()
a='static double fbAuction=0;';assert s.count(a)==1;s=s.replace(a,'static double mcTransport=0,mcTT=10;static int mcIter=20;'+a)
a='const bool spIid=sparseGain&&!pathFam;';assert s.count(a)==1;s=s.replace(a,a+'mcTransport=(spIid||getenv("MC_ALL"))&&getenv("MC_TRANSPORT")?atof(getenv("MC_TRANSPORT")):0;mcTT=getenv("MC_TEMP")?atof(getenv("MC_TEMP")):10;mcIter=getenv("MC_ITER")?atoi(getenv("MC_ITER")):20;')
a='auto origOV=hOV;';assert s.count(a)==1
s=s.replace(a,a+r'''
vector<double>trKernel,trFloor,trV,trU,trP,trDen;
const bool transport=mcTransport>0&&fbRd<7;
const double trT=alpha*mcTT;
if(transport){trKernel.resize((size_t)n*HK);trFloor.resize(n);trV.assign(n,1);trU.resize(n);trP.resize(n);trDen.resize(n);
for(int x=0;x<n;x++){double top=origOC[(size_t)x*HK]>=0?origOV[(size_t)x*HK]:hOF[x];
trFloor[x]=exp((hOF[x]-top)/trT)/n;
for(int j=0;j<HK;j++)if(origOC[(size_t)x*HK+j]>=0)trKernel[(size_t)x*HK+j]=max(0.,exp((origOV[(size_t)x*HK+j]-top)/trT)-trFloor[x]);}}
''')
a=s.index('fill(auction. begin(),auction.end(),0.f);',s.index('for(int k=0;'))
b=s.index('}vector<pair<float,short>>tmp;',a)+1
original=s[a:b]
new=r'''
if(transport){
fill(trP.begin(),trP.end(),.01);for(const auto&s:cur)for(int w=0;w<WD;w++){uint64_t bits=~s.pl[w];while(bits){int x=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;trP[x]+=1.;}}
for(double&p:trP)p/=(cur.size()+.02);
for(int it=0;it<mcIter;it++){
 double vs=0;for(double v:trV)vs+=v;
 for(int x=0;x<n;x++){double den=trFloor[x]*vs;for(int j=0;j<HK;j++){int y=origOC[(size_t)x*HK+j];if(y<0)break;den+=trKernel[(size_t)x*HK+j]*trV[y];}trU[x]=trP[x]/max(1e-100,den);}
 double us=0;for(int x=0;x<n;x++)us+=trFloor[x]*trU[x];fill(trDen.begin(),trDen.end(),us);
 for(int x=0;x<n;x++)for(int j=0;j<HK;j++){int y=origOC[(size_t)x*HK+j];if(y<0)break;trDen[y]+=trKernel[(size_t)x*HK+j]*trU[x];}
 double mx=1e-100;for(int x=0;x<n;x++){trV[x]=trP[x]/max(1e-100,trDen[x]);mx=max(mx,trV[x]);}for(double&v:trV)v/=mx;
}
double av=0,psum=0;for(int x=0;x<n;x++){auction[x]=-trT*log(max(1e-100,trV[x]));av+=trP[x]*auction[x];psum+=trP[x];}av/=max(1e-30,psum);
for(int x=0;x<n;x++)auction[x]=(auction[x]-av)*mcTransport;
}else{'''+original+r'''}
'''
s=s[:a]+new+s[b:]
(H/'transport.cpp').write_text(s)
s=(H/'pilot.py').read_text().replace("H/'rank'","H/'transport'").replace("MC_WEIGHT=weight","MC_TRANSPORT=weight,MC_TEMP=a.temp,MC_ITER=a.iter").replace("default='rank-pilot'","default='transport-pilot'")
s=s.replace("a=ap.parse_args()","ap.add_argument('--temp',default='10');ap.add_argument('--iter',default='20');a=ap.parse_args()")
(H/'pilot_transport.py').write_text(s)
