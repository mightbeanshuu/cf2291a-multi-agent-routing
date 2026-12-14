# p5: size: drop env tuning knobs (defaults unchanged; ROUTE_SECONDS/ROUTE_SEED kept) and unused lookahead fields
import sys,re
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('if(getenv("ROUTE_LAMC"))LAMC=atof(getenv("ROUTE_LAMC"));','')
rep('&&!getenv("ROUTE_LAMC")&&!(getenv("ROUTE_SPNEW")&&!atoi(getenv("ROUTE_SPNEW")))','')
rep('if(PATHGATE&&!(getenv("ROUTE_PATHGATE")&&atoi(getenv("ROUTE_PATHGATE"))==0)&&n>40)','if(PATHGATE&&n>40)')
rep('if(!getenv("ROUTE_GP"))GP=2;if(!getenv("ROUTE_GPRED"))GPRED=1;if(!getenv("ROUTE_LAMC"))LAMC=PLAMC;','GP=2;GPRED=1;LAMC=PLAMC;')
rep('if(getenv("ROUTE_NOCORR"))corrFam=false;','')
rep('!(getenv("ROUTE_FB")&&!atoi(getenv("ROUTE_FB")))&&((!sparseGain&&!pathFam)||(getenv("ROUTE_FB")?atoi(getenv("ROUTE_FB"))==2:FBALL0))','((!sparseGain&&!pathFam)||FBALL0)')
for k in ['FBD1','FBD2','FBK','SPR']:rep('getenv("ROUTE_%s")?atoi(getenv("ROUTE_%s")):'%(k,k),'')
for k in ['ASR','R0F']:rep('getenv("ROUTE_%s")?atof(getenv("ROUTE_%s")):'%(k,k),'')
rep('if(getenv("ROUTE_NOLAM"))wall=false;','')
rep('&&!getenv("ROUTE_LAMC")){LAMC=fl','){LAMC=fl')
rep('(spFam&&!SPNEW&&!getenv("ROUTE_ORQ"))','(spFam&&!SPNEW)')
rep('&&!getenv("ROUTE_FINISH_SECONDS")','')
rep('#define ORENV(name,def) (getenv("ROUTE_" #name)?atoi(getenv("ROUTE_" #name)):def)\n','')
s,c=re.subn(r'ORENV\(\w+,','(',s);assert c==19,c
rep('auto spv=[&](const char*e,int rd,double d){const char*p=getenv(e);if(!p)return d;for(int i=0;i<rd;i++){const char*q=strchr(p,\',\');if(!q)break;p=q+1;}return atof(p);};','')
rep('if(spIid){fbHT=spv("ROUTE_SPHT",rd,FBHT0);fbHB=(int)spv("ROUTE_SPHB",rd,FBHBSP0);fbAuction=spv("ROUTE_SPAU",rd,1.0);fbAG=(int)spv("ROUTE_SPAG",rd,8);}','if(spIid){fbHT=FBHT0;fbHB=FBHBSP0;fbAuction=1.0;fbAG=8;}')
# unused FBX fields
rep('const float*hIV,*hOV,*hV,*hIF,*hOF,*auc;','const float*hOV,*hV,*hOF,*auc;')
rep('FBX{hIC.data(),hOC.data(),hIV.data(),hOV.data(),hV.data(),hIF.data(),hOF.data(),','FBX{hIC.data(),hOC.data(),hOV.data(),hV.data(),hOF.data(),')
rep('const float*d01,*s0;','const float*s0;')
rep('vector<float> xd01(n),xs0(n);','vector<float> xs0(n);')
rep('else{xs0[x]=ov[0]+auction[x];xd01[x]=ov[0]-(xc1[x]>=0?ov[1]:hOF[x]);}','else xs0[x]=ov[0]+auction[x];')
rep('xc1.data(),xd01.data(),xs0.data()','xc1.data(),xs0.data()')
rep('*__restrict auc=X.auc,*__restrict d01=X.d01,*__restrict s0=X.s0;','*__restrict auc=X.auc,*__restrict s0=X.s0;')
assert 'getenv("ROUTE_' not in s.replace('getenv("ROUTE_SECONDS")','').replace('getenv("ROUTE_SEED")','')
open(sys.argv[2],'w').write(s)
