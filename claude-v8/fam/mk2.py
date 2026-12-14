# mk2.py OUT [dev] [KEY=VAL] : v14a1 + sparse-iid-only: beam time reserve SPSEC, strong-link child filter (GS raw S threshold, frontier F)
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
outp=sys.argv[1];dev='dev' in sys.argv[2:];P=dict(a.split('=',1) for a in sys.argv[2:] if '=' in a)
src=open(R+'/releases/v14a1/submission.cpp').read()
def rep(a,b):
    global src
    assert src.count(a)==1,(src.count(a),a[:90]);src=src.replace(a,b)
L0=src.split('\n')[0]
src=src.replace(L0,'// %s: %s'%(P.get('NAME','v14fdev'),P.get('DESC','v14a1 + sparse-iid family only: dev')),1)
rep('static std::vector<float> gARC;','static double fbGS=0;static std::vector<float> gARC;')
# strong-link mask: good[a] = {b : S >= fbGS} when fbGS>0 ; first layer unrestricted
rep('if(useGood){good.assign((size_t)n*WD,0);vector<int> id(n);',
    'if(useGood&&fbGS>0){good.assign((size_t)n*WD,0);for(int a=0;a<n;a++){const double*sr=I.S+(size_t)sm[a]*n;for(int b=0;b<n;b++)if(b!=a&&sr[sm[b]]>=fbGS)good[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);}}\nelse if(useGood){good.assign((size_t)n*WD,0);vector<int> id(n);')
rep('bool ok=(cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted)',
    'bool ok=(cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||(fbGS>0&&!grow))')
rep('if(restricted||useF){const uint64_t*em=restricted?EM.data()+(size_t)dc*WD:EM.data()+(size_t)(n-1)*WD,*fm=FM.data()+(size_t)k*WD;int p=s.minRank;\nfor(int ww=w;ww<WD;ww++){uint64_t eb=~s.pl[ww]&em[ww]&fm[ww];',
    'const uint64_t*gm=(fbGS>0&&grow&&!restricted)?grow:nullptr;if(restricted||useF||gm){const uint64_t*em=restricted?EM.data()+(size_t)dc*WD:EM.data()+(size_t)(n-1)*WD,*fm=FM.data()+(size_t)k*WD;int p=s.minRank;\nfor(int ww=w;ww<WD;ww++){uint64_t eb=~s.pl[ww]&em[ww]&fm[ww];if(gm){const int a=s.minRank+D1-(ww<<6);eb&=gm[ww]|(a<=0?0:a>=64?~0ULL:((1ULL<<a)-1));}')
if dev or P.get('IO')=='1':
    rep("static double fbGS=0;","static double fbGS=0;static int fbIO=0;")
    src=src.replace('(aLO[t]+auction[t])','(fbIO?0.f:aLO[t]+auction[t])')
    rep('const bool o=!(fbAuction>0&&(k+1)%fbAG==0);','const bool o=!fbIO&&!(fbAuction>0&&(k+1)%fbAG==0);')
    rep('fbAG=(int)spv("ROUTE_SPAG",rd,8);}','fbAG=(int)spv("ROUTE_SPAG",rd,8);fbIO=%s;if(fbIO){fbAuction=0;fbHT=%s;}}'%(('getenv("ROUTE_SPIO")?1:0','spv("ROUTE_SPHT",rd,FBHT0)') if dev else ('1',P.get('HT','FBHT0'))))
    rep('fbRd=7;fbHG=0;fbHM=0;','fbRd=7;fbHG=0;fbHM=0;fbIO=0;')
rep('fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;','fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=spIid?%s:12;'%('(getenv("ROUTE_SPHK")?atoi(getenv("ROUTE_SPHK")):12)' if dev else P.get('HK','12')))
if dev:
    g='getenv("ROUTE_SPGS")?atof(getenv("ROUTE_SPGS")):0'; sec='getenv("ROUTE_SPSEC")?atof(getenv("ROUTE_SPSEC")):.4'; cap='getenv("ROUTE_SPSEC")?9.0:FBSECSP0'
else:
    g=P.get('GS','0'); sec=P.get('SEC','.4'); cap='9.0' if 'SEC' in P else 'FBSECSP0'
    if 'D2' in P: rep('#define FBD2SP0 200','#define FBD2SP0 %s'%P['D2'])
    if 'F' in P:
        rep('FBD1=getenv("ROUTE_FBD1")?atoi(getenv("ROUTE_FBD1")):(spIid?FBD1SP0:FBD)','FBD1=getenv("ROUTE_FBD1")?atoi(getenv("ROUTE_FBD1")):(spIid?%s:FBD)'%P['F'])
        rep('FBK=getenv("ROUTE_FBK")?atoi(getenv("ROUTE_FBK")):(spIid?FBKSP0:0)','FBK=getenv("ROUTE_FBK")?atoi(getenv("ROUTE_FBK")):(spIid?1:0)')
rep('const double FBSEC=(ordFam&&FBR>1?min<double>(FBSECORD0,limit-elapsed()-.35):min<double>(FBSECSP0,limit-elapsed()-.4));',
    'fbGS=spIid?%s:0;const double FBSEC=(ordFam&&FBR>1?min<double>(FBSECORD0,limit-elapsed()-.35):spIid?min<double>(%s,limit-elapsed()-(%s)):min<double>(FBSECSP0,limit-elapsed()-.4));'%(g,cap,sec))
open(outp,'w').write(src);print(len(src.encode()),'bytes')
