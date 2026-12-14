from pathlib import Path
import re,json
H=Path(__file__).resolve().parent;s=(H/'control.cpp').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static double fbAuction=0;','static double mcWeight=0;static double mcCoef[8]={1,0,0,0,0,0,0,0};static double fbAuction=0;')
rep('const bool spIid=sparseGain&&!pathFam;',r'''const bool spIid=sparseGain&&!pathFam;mcWeight=spIid&&getenv("MC_WEIGHT")?atof(getenv("MC_WEIGHT")):0;
if(getenv("MC_COEF")){const char*p=getenv("MC_COEF");for(int i=0;i<8;i++){char*e;mcCoef[i]=strtod(p,&e);if(e==p)abort();p=e;while(*p==','||*p==' ')p++;}}''')
# Sum the first three raw moments of the live short-valued marginal cache.
a=s.index('static void fbFull(');b=s.index('static void fbUpd(',a);full=s[a:b]
a0='d[0]=A;\nd[1]=HO;';assert full.count(a0)==1
full=full.replace(a0,a0+'''d[2]=d[3]=d[4]=0;for(int w=0;w<WD;w++){uint64_t bits=~pl[w];while(bits){int x=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;double a=G[x];d[2]+=a;d[3]+=a*a;d[4]+=a*a*a;}}''')
s=s[:a]+full+s[b:]
a=s.index('static void fbUpd(');b=s.index('template<class TU>',a);upd=s[a:b]
a0='double d0=d[0],d1=d[1];';assert upd.count(a0)==1
upd=upd.replace(a0,a0+'''double gone=G[t];d[2]-=gone;d[3]-=gone*gone;d[4]-=gone*gone*gone;
auto addG=[&](int x,int dv){double a=G[x];G[x]=(short)(G[x]+dv);double b=G[x];d[2]+=b-a;d[3]+=b*b-a*a;d[4]+=b*b*b-a*a*a;};''')
for old,new in [
('G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);','addG(oc[j],-(qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t])));'),
('G[x]+=qV[x*H1+ni]-qV[x*H1+idx];','addG(x,qV[x*H1+ni]-qV[x*H1+idx]);'),
('G[oc[jn]]+=qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]);','addG(oc[jn],qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]));'),
('G[oc[jn]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);','addG(oc[jn],qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]));')]:
 assert upd.count(old)==1,old;upd=upd.replace(old,new)
s=s[:a]+upd+s[b:]
rep('xD.resize((size_t) 4*W);','xD.resize((size_t) 10*W);')
s,n=re.subn(r'xD\[z\*2', 'xD[z*5',s);assert n==2,n
s,n=re.subn(r'xD\[z0\*2', 'xD[z0*5',s);assert n==2,n
s,n=re.subn(r'xD.data\(\)\+z\*2', 'xD.data()+z*5',s);assert n==2,n
rep('d[1]=xD[z0*5+1];','d[1]=xD[z0*5+1];d[2]=xD[z0*5+2];d[3]=xD[z0*5+3];d[4]=xD[z0*5+4];')
rep('memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));','memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));lo[t]=xF[z0*n+t];')
rep('uniq.clear();',r'''
if(inc&&mcWeight&&fbRd<7&&k+1<n){
for(int id:sel){const FBQ q=fbQ(props[id]);const St&s=cur[q.parent];const double*d=xD.data()+(size_t)s.hist*5;
 double gt=xF[(size_t)s.hist*n+q.t],scale=X.q;
 double iv=hV[(size_t)q.t*H1+fbNx(s.pl,hIC.data()+(size_t)q.t*HK,0,HK)];
 double f[8]={pm[id]+pOff,s.val+(s.last>=0?Wt[(size_t)s.last*n+q.t]:0),-(s.cost+pr[id])/(double)I.B,
 d[0]-iv,d[1]-gt*scale+iv,scale*(d[2]-gt),scale*scale*(d[3]-gt*gt)/alpha,scale*scale*scale*(d[4]-gt*gt*gt)/(alpha*alpha)};
 double pred=0;for(int j=0;j<8;j++)pred+=mcCoef[j]*f[j];pm[id]+=mcWeight*(pred-f[0]);
}}
#ifdef MOM_AUDIT
if(inc&&k%37==0){for(const auto&s:cur){double sums[3]={0,0,0};const short*G=xF.data()+(size_t)s.hist*n;for(int w=0;w<WD;w++){uint64_t bits=~s.pl[w];while(bits){int x=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;double a=G[x];sums[0]+=a;sums[1]+=a*a;sums[2]+=a*a*a;}}
const double*d=xD.data()+(size_t)s.hist*5;for(int j=0;j<3;j++)if(fabs(sums[j]-d[j+2])>1e-8*max(1.,fabs(sums[j]))){fprintf(stderr,"moment mismatch k%d j%d expected %.12g got %.12g\n",k,j,sums[j],d[j+2]);abort();}}}
#endif
uniq.clear();''')
(H/'moments.cpp').write_text(s)
s=(H/'pilot.py').read_text().replace("H/'rank'","H/'moments'").replace("default='rank-pilot'","default='moments-pilot'")
s=s.replace("D=R/'results'/", "co=json.loads((R/'results/c925-projected/frozen-model.json').read_text())['coefficients'];os.environ['MC_COEF']=','.join(map(str,co))\nD=R/'results'/")
(H/'pilot_moments.py').write_text(s)
