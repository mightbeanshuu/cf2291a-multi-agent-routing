from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE.parent/'codex-919/baseline.cpp').read_text()
def rep(a,b):
    global s
    assert s.count(a)==1,(a[:100],s.count(a))
    s=s.replace(a,b)

rep('static double fbAuction=0;', 'static long long lazyQueries=0,lazyRetries=0,lazyProps=0;\nstatic double fbAuction=0;')
nxstart=s.index('static inline int fbNx(')
nxend=s.index('\nstatic void fbFull',nxstart)
nx=s[nxstart:nxend]
s=s[:nxstart]+s[nxend:]
s=s.replace('struct FBPr{',nx+'\nstruct FBPr{',1)
rep('const uint8_t*__restrict aPI,const float*__restrict aLO,','const short*__restrict hIC,const double*__restrict lossFloor,')
rep('hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])',
    'hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*(H1-1),0,H1-1)]+(lossFloor[t]+auc[t])')
start=s.index('static void fbFull(')
end=s.index('template<class TU> static std::vector<int> fastBeam',start)
s=s[:start]+'''static void fbLeanFull(const FBX&X,const uint64_t*pl,int minRank,double*d){
    double a=0,b=0;const int n=X.n,HK=X.HK;
    for(int ww=minRank>>6;ww<X.WD;ww++){uint64_t bits=~pl[ww];while(bits){
        int x=(ww<<6)+__builtin_ctzll(bits);bits&=bits-1;
        const int i=fbNx(pl,X.hIC+(size_t)x*HK,0,HK),j=fbNx(pl,X.hOC+(size_t)x*HK,0,HK);
        a+=X.hV[(size_t)x*X.H1+i];b+=(j<HK?X.hOV[(size_t)x*HK+j]:X.hOF[x])+X.auc[x];
    }}d[0]=a;d[1]=b;
}
static void fbLeanUpd(const FBX&X,const uint64_t*pl,int t,double*d,bool outgoing){
    const int HK=X.HK;double a=d[0],b=d[1];
    const int i=fbNx(pl,X.hIC+(size_t)t*HK,0,HK);
    a-=X.hV[(size_t)t*X.H1+i];
    if(outgoing){const int j=fbNx(pl,X.hOC+(size_t)t*HK,0,HK);
        b-=(j<HK?X.hOV[(size_t)t*HK+j]:X.hOF[t])+X.auc[t];}
    for(int e=X.rIs[t];e<X.rIs[t+1];e++){
        const int x=X.rIx[e],idx=X.rIi[e];if((pl[x>>6]>>(x&63))&1)continue;
        const int ni=fbNx(pl,X.hIC+(size_t)x*HK,0,HK);if(ni<idx)continue;
        a+=X.hV[(size_t)x*X.H1+ni]-X.hV[(size_t)x*X.H1+idx];
    }
    if(outgoing)for(int e=X.rOs[t];e<X.rOs[t+1];e++){
        const int x=X.rOx[e],idx=X.rOi[e];if((pl[x>>6]>>(x&63))&1)continue;
        const int ni=fbNx(pl,X.hOC+(size_t)x*HK,0,HK);if(ni<idx)continue;
        b+=(ni<HK?X.hOV[(size_t)x*HK+ni]:X.hOF[x])-X.hOV[(size_t)x*HK+idx];
    }d[0]=a;d[1]=b;
}
static double fbLeanLoss(const FBX&X,const uint64_t*pl,int t){
    const int HK=X.HK;double loss=0;
    for(int e=X.rOs[t];e<X.rOs[t+1];e++){
        const int x=X.rOx[e],idx=X.rOi[e];if((pl[x>>6]>>(x&63))&1)continue;
        const short*oc=X.hOC+(size_t)x*HK;
        const int j=fbNx(pl,oc,0,HK);if(j!=idx)continue;
        const int j2=fbNx(pl,oc,j+1,HK);const float*ov=X.hOV+(size_t)x*HK;
        loss+=(double)ov[j]-(double)(j2<HK?ov[j2]:X.hOF[x]);
    }return loss;
}
''' + s[end:]
rep('double val;int hist;', 'double val,haux[2];int hist;')
rep('const int AB=2*n;', '')
rep('vector<uint8_t> xB;vector<float> xF;vector<double> xD;vector<int> fr,pc;', 'vector<double> lossFloor(n);')
rep('if(inc){xB.resize((size_t)2*W*AB);xF.resize((size_t)2*W*n);xD.resize((size_t)4*W);for(int i=2*W-1;i>0;i--)fr.push_back(i);}', '')
rep('for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;fbFull(X,cur[i].pl,cur[i].minRank,xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);}', '''
fill(lossFloor.begin(),lossFloor.end(),-1e-12);
for(int x=0;x<n;x++)for(int j=0;j<HK;j++){int t=hOC[(size_t)x*HK+j];if(t<0)break;
lossFloor[t]+=min(0.0,(double)hOV[(size_t)x*HK+j]-(double)hOF[x]);}
for(St&st:cur)fbLeanFull(X,st.pl,st.minRank,st.haux);
''')
rep('const float*,int,const uint8_t*,const float*,const float*,double',
    'const float*,int,const short*,const double*,const float*,double')
start=s.index('for(int pi=0;pi<(int)cur.size();pi++){if(inc&&pi+2<')
end=s.index('\nconst St&s=cur[pi];',start)
s=s[:start]+'for(int pi=0;pi<(int)cur.size();pi++){'+s[end:]
rep('double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;\nif(inc){const size_t z=s.hist;aPI=xB.data()+z*AB;aLO=xF.data()+z*n;Hb=fbHT*(xD[z*2]+xD[z*2+1]);}',
    'const double Hb=inc?fbHT*(s.haux[0]+s.haux[1]):0;')
rep('H1,aPI,aLO,auction.data(),base,', 'H1,hIC.data(),lossFloor.data(),auction.data(),base,')
start=s.index('sel.clear();\nif((int)P<=W2e)')
end=s.index('\nuniq.clear();',start)
selector=s[start:end].replace('W2e','wantCount')
s=s[:start]+'''auto pickUpper=[&](int wantCount){
'''+selector+'''
};
int screened=inc?min<size_t>(P,4*W2e):W2e;
vector<double> exactValues;
for(;;){
    pickUpper(screened);
    if(!inc)break;
    double upperCut=1e300;exactValues.resize(sel.size());
    for(size_t j=0;j<sel.size();j++){
        int id=sel[j];const Pr&q=props[id];upperCut=min(upperCut,pm[id]);
        const double loss=fbLeanLoss(X,cur[q.parent].pl,q.t);lazyQueries++;
        exactValues[j]=pm[id]-fbHT*(loss-lossFloor[q.t]);
    }
    const int keep=min(W2e,(int)sel.size());
    vector<int> ranks(sel.size());iota(ranks.begin(),ranks.end(),0);
    if(keep<(int)ranks.size())nth_element(ranks.begin(),ranks.begin()+keep-1,ranks.end(),[&](int a,int b){return exactValues[a]>exactValues[b];});
    double threshold=1e300;for(int j=0;j<keep;j++)threshold=min(threshold,exactValues[ranks[j]]);
    if(screened>=(int)P||threshold>=upperCut){
#ifdef LAZY_AUDIT
        vector<double> oracle;oracle.reserve(P);
        for(size_t id=0;id<P;id++){const Pr&q=props[id];const double loss=fbLeanLoss(X,cur[q.parent].pl,q.t);
            if(loss+1e-11<lossFloor[q.t])abort();oracle.push_back(pm[id]-fbHT*(loss-lossFloor[q.t]));}
        nth_element(oracle.begin(),oracle.begin()+keep-1,oracle.end(),greater<double>());
        if(fabs(oracle[keep-1]-threshold)>1e-10){fprintf(stderr,"lazy pruning mismatch %.15g %.15g\\n",oracle[keep-1],threshold);abort();}
#endif
        vector<int> chosen;chosen.reserve(keep);
        for(int j=0;j<keep;j++){int ix=ranks[j],id=sel[ix];pm[id]=exactValues[ix];chosen.push_back(id);}
        sel.swap(chosen);break;
    }
    lazyRetries++;screened=min<size_t>(P,(size_t)screened*2);
}
lazyProps+=P;
''' + s[end:]
start=s.index('if(inc){pc.assign(cur.size(),0);')
end=s.index('\nc.pl[t>>6]',start)
s=s[:start]+'''for(size_t ui=0;ui<uniq.size();ui++){
const int id=uniq[ui];const Pr&q=props[id];nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;
'''+s[end:]
rep('if(own)fr.push_back(cur[q.parent].hist);','')
start=s.index('if(inc&&k+1<n){const bool o=')
end=s.index('\n}\nif(nxt.empty())',start)
s=s[:start]+'''if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);fbLeanUpd(X,c.pl,t,c.haux,o);
#ifdef LAZY_AUDIT
if(o){double actual[2];fbLeanFull(X,c.pl,c.minRank,actual);
if(fabs(actual[0]-c.haux[0])>1e-5||fabs(actual[1]-c.haux[1])>1e-5){fprintf(stderr,"lazy auxiliary mismatch\\n");abort();}}
#endif
}
''' + s[end:]
(HERE/'lazy-full.cpp').write_text(s)
(HERE/'lazy.h').write_text(s[:s.index('typedef unsigned long long ull;')])
driver=(HERE.parent/'codex-918/smooth.cpp').read_text().replace('beam-smooth.h','lazy.h')
driver=driver.replace('fbSmooth=setting("DB_WEIGHT",0);','')
driver=driver.replace('"{\\"seconds\\":%.6f}\\n",double(clock()-start)/CLOCKS_PER_SEC',
    '"{\\"seconds\\":%.6f,\\"queries\\":%lld,\\"retries\\":%lld,\\"props\\":%lld}\\n",double(clock()-start)/CLOCKS_PER_SEC,lazyQueries,lazyRetries,lazyProps')
(HERE/'lazy.cpp').write_text(driver)
