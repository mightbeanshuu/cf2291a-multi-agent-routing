from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE.parent/'codex-918/current-baseline.cpp').read_text()
s=s.replace('static double fbAuction=0;', 'static double fbReachCost=0;\nstatic double fbAuction=0;')
start=s.index('auto lv=[&](int y,int x)->float{')
end=s.index('\nfor(int x=0;x<n;x++){',start)
old=s[start:end]
extra='''auto pairRegret=[&](int y,int x)->double{
    const int a=min(x,y),b=max(x,y);int lo=a,hi=b;
    while(lo+1<hi){int mid=(lo+hi)/2;
        if((__int128)oR[mid]*(pR[a]+pR[b])<=(__int128)pR[mid]*(oR[a]+oR[b]))lo=mid;else hi=mid;}
    double z=(cO[lo+1]-cO[a+1])*pR[a]-(cP[lo+1]-cP[a+1])*oR[a]
        +(cP[b]-cP[lo+1])*oR[b]-(cO[b]-cO[lo+1])*pR[b];
    if(y>x)z+=(double)oR[y]*pR[x]-(double)pR[y]*oR[x];return max(0.0,z);
};
'''
new=old.replace('double v=Wt[(size_t)y*n+x];','double v=Wt[(size_t)y*n+x];if(fbReachCost>0)return (float)(v-fbReachCost*pairRegret(y,x)/(double)I.B);')
s=s[:start]+extra+new+s[end:]
assert s.count('abs(y-x)<=fbHB')==2
s=s.replace('abs(y-x)<=fbHB','(fbReachCost>0||abs(y-x)<=fbHB)')
(HERE/'reach.h').write_text(s[:s.index('typedef unsigned long long ull;')])
s=s.replace('fbRd=rd;const double tr0=elapsed();',
    'fbReachCost=(spIid||rd>0)?(getenv("ROUTE_REACH")?atof(getenv("ROUTE_REACH")):(spIid?.6:1.2)):0;fbRd=rd;const double tr0=elapsed();')
(HERE/'reach-full.cpp').write_text(s)
old='const double cpu0=processCpuSeconds(),wallCap=limit*1.4;'
s=s.replace(old,old+'const double cpuScale=getenv("ROUTE_CPU_SCALE")?atof(getenv("ROUTE_CPU_SCALE")):2.59;')
s=s.replace('return max(processCpuSeconds()-cpu0,wall*limit/wallCap);',
    'return cpuScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
(HERE/'reach-full-scaled.cpp').write_text(s)
driver=(HERE.parent/'codex-918/smooth.cpp').read_text().replace('beam-smooth.h','reach.h')
driver=driver.replace('fbSmooth=setting("DB_WEIGHT",0);','fbReachCost=setting("DB_WEIGHT",0);')
(HERE/'reach.cpp').write_text(driver)
