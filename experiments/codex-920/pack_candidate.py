from pathlib import Path
import re,hashlib,json
ROOT=Path(__file__).resolve().parents[2];D=Path(__file__).resolve().parent
src=(D/'baseline.cpp').read_text()
fb=(D/'fb-dag.h').read_text().replace('static double fbAuction=0;static bool fbDag=false;', 'static double fbAuction=1.5;static bool fbDag=true;')
a=fb.index('// potentials from a reference order');b=fb.index('static double fbAuction',a);fb=fb[:a]+fb[b:]
a=fb.index('   else if(useH){double HIn=0,HOut=0,LIn=0;');e='    Hb=fbHT*(hwi*(HIn-LIn)+hwo*HOut);}\n';b=fb.index(e,a)+len(e);fb=fb[:a]+fb[b:]
fb=re.sub(r'#ifdef FBX\n.*?#endif\n','',fb,flags=re.S)
# Header comments contain no literals with //; the emitted solver body is unchanged.
fb='\n'.join(line.split('//',1)[0].strip() for line in fb.splitlines() if line.split('//',1)[0].strip())+'\n'
a=src.index('struct FBIn{');b=src.index('typedef unsigned long long ull;',a)
src=src[:a]+fb+src[b:]
# CB_ON is fixed at zero in v13f: omit that disabled old constructor to fit 65535 bytes.
assert '#define CB_ON 0' in src
a=src.index('struct CBInput{');b=src.index('static int cbUsed=0;',a);src=src[:a]+src[b:]
a=src.index('if(!unconstrained&&n>22&&CB_ON){');b=src.index('int fbUsed=0;',a);src=src[:a]+src[b:]
src=src.replace('#define FBDIAG 1\n','')
src=re.sub(r'#ifdef FBDIAG\n.*?#endif\n','',src,flags=re.S)
src=src.replace(src.splitlines()[0], '// v14-c920: v13f plus precedence-aware lookahead and layer-shared connection prices.')
assert len(src.encode())<=65535,len(src)
(ROOT/'solver-c920.cpp').write_text(src)
(ROOT/'solver-c920-base.cpp').write_bytes((D/'baseline.cpp').read_bytes())
print('Candidate bytes:',len(src.encode()),'SHA256:',hashlib.sha256(src.encode()).hexdigest())
