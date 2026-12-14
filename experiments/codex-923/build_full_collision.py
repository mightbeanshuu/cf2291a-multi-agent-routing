from pathlib import Path
import sys,re,subprocess
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
sys.path.insert(0,str(ROOT/'claude-v8/speed/r4'))
from minify import minify
from macro2 import compress
base=(HERE/'m5-expanded.cpp').read_text()
old=(ROOT/'claude-v8/compact/c5.cpp').read_text();old=old[old.index('struct FBIn{'):old.index('typedef unsigned long long ull;')]
# Check that replacement preserves the exact champion beam before injecting our experiment.
start=base.index('struct FBIn{');end=base.index('typedef unsigned long long ull;')
norm=lambda s:re.sub(r'\s+','',s)
assert norm(base[start:end])==norm(old),'champion header differs; review before replacing'
for name in sys.argv[1:] or ['base','collision']:
    s=base
    if name!='base':
        kind='collision-'+name if name in ['incoming','outgoing'] else ('collision-packed' if name.startswith('packed') else 'collision-parent')
        header=(HERE/f'{kind}.h').read_text();header=header[header.index('struct FBIn{'):]
        header=re.sub(r'#ifdef COLLISION_AUDIT\n.*?#endif\n','',header,flags=re.S)
        header=header.replace('template<class TU> static std::vector<int> fastBeam','template<bool CP,class TU> static std::vector<int> collisionBeam')
        header=header.replace('struct St{CPCache cp;','struct CPEmpty{};struct St{typename std::conditional<CP,CPCache,CPEmpty>::type cp;')
        header=header.replace('if(fbCollision>0)cpBuild(X,cur[i].pl,cur[i].cp);','if constexpr(CP)cpBuild(X,cur[i].pl,cur[i].cp);')
        a='const bool restricted=dc<n-1;const double base='
        header=header.replace(a,'double cpTerm=0;if constexpr(CP)cpTerm=fbHT*fbCollision*X.q*(s.cp.penalty[0]+s.cp.penalty[1])*(n-k-1.)/(n-k);\n'+a)
        a='-((fbCollision>0&&k>=fbCollisionStart*n)?fbHT*fbCollision*X.q*(s.cp.penalty[0]+s.cp.penalty[1])*(n-k-1.)/(n-k):0)'
        assert header.count(a)==1;header=header.replace(a,'-cpTerm')
        header=header.replace('if(fbCollision>0){for(int side=','if constexpr(CP){for(int side=')
        header+='''template<class TU>static std::vector<int> fastBeam(const FBIn&I,int W,int D1,int D2,int K,double LAM,double Gest,TU up,FBStat*stat=nullptr){
return fbCollision>0?collisionBeam<true>(I,W,D1,D2,K,LAM,Gest,up,stat):collisionBeam<false>(I,W,D1,D2,K,LAM,Gest,up,stat);}
'''
        s=s[:start]+header+s[end:]
        a='const bool spIid=sparseGain&&!pathFam;'
        gate='(spIid||(!sparseGain&&!pathFam&&gStar<0))' if name=='packedall' else 'spIid'
        assert s.count(a)==1;s=s.replace(a,a+f'fbCollision={gate}?(getenv("DB_WEIGHT")?atof(getenv("DB_WEIGHT")):.5):0;')
    a='return max(processCpuSeconds()-cpu0,wall*limit/wallCap);'
    assert s.count(a)==1
    s=s.replace(a,'return clockScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
    a='auto elapsed=[&]()';assert s.count(a)==1
    s=s.replace(a,'const double clockScale=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1;'+a)
    (HERE/f'full-{name}.pre.cpp').write_text(s)
    packed=compress(minify(s));(HERE/f'full-{name}.cpp').write_text(packed)
    print(name,len(packed.encode()),flush=True)
    subprocess.run(['clang++','-O2','-std=c++17',str(HERE/f'full-{name}.cpp'),'-o',str(HERE/f'full-{name}')],check=True)
