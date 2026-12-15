#!/usr/bin/env python3
# bench.py IN_h.cpp GENV.h OUT.cpp : after each level's generation, run it again with fbGenV (from GENV.h) into
# scratch arrays, time that second pass (W>=1000 only) and count mismatches against the real arrays.
# Build with -DCTRL to make the second pass use the original fbGen (warm-cache control).
import sys
s = open(sys.argv[1]).read(); gv = open(sys.argv[2]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)
hdr = '#include <mach/mach_time.h>\nstatic double gBT=0;static long long gBM=0,gBN=0;static struct GBP{~GBP(){fprintf(stderr,"GENV %.4f mism %lld lv %lld\\n",gBT*125e-9/3,gBM,gBN);}}gBP;\n'
rep('struct FBR{', hdr + gv + '\nstruct FBR{')
i = s.index('for(int pi=0;pi<(int)cur.size();pi++){if(inc&&pi+2'); j = s.index('}const size_t P=np;')
loop = s[i:j+1]
loop2 = (loop.replace('size_t np=0;', '').replace('np', 'nq').replace('pm.data(),props.data(),pr.data()', 'pm2.data(),pp2.data(),pr2.data()')
         .replace('if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}', '')
         .replace('if(nq+n>pr.size()){pr.resize((nq+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}', 'if(nq+n>pr2.size()){pr2.resize((nq+n)*5/4);pm2.resize(pr2.size());pp2.resize(pr2.size());}')
         .replace('gTab[F]', 'gTabV[F]'))
assert 'gTabV[F]' in loop2 and 'pr2.resize' in loop2
blk = ('{static std::vector<float> pm2;static std::vector<uint32_t> pp2;static std::vector<long long> pr2;'
       '\n#ifdef CTRL\nstatic decltype(&fbGen<0>) gTabV[16]={fbGen<0>,fbGen<1>,fbGen<2>,fbGen<3>,fbGen<4>,fbGen<5>,fbGen<6>,fbGen<7>,fbGen<8>,fbGen<9>,fbGen<10>,fbGen<11>,fbGen<12>,fbGen<13>,fbGen<14>,fbGen<15>};\n'
       '#else\nstatic decltype(&fbGen<0>) gTabV[16]={fbGenV<0>,fbGenV<1>,fbGenV<2>,fbGenV<3>,fbGenV<4>,fbGenV<5>,fbGenV<6>,fbGenV<7>,fbGenV<8>,fbGenV<9>,fbGenV<10>,fbGenV<11>,fbGenV<12>,fbGenV<13>,fbGenV<14>,fbGenV<15>};\n#endif\n'
       'size_t nq=0;const uint64_t _b0=mach_absolute_time();' + loop2 + 'if(W>=1000){gBT+=mach_absolute_time()-_b0;gBN++;}'
       'if(nq!=np||memcmp(pm2.data(),pm.data(),np*4)||memcmp(pp2.data(),props.data(),np*4)||memcmp(pr2.data(),pr.data(),np*8))gBM++;}')
s = s[:j+1] + blk + s[j+1:]
open(sys.argv[3], 'w').write(s)
if len(sys.argv) > 4:
    s = open(sys.argv[3]).read()
    a = 'OPv[2*t]=oR[t]=I.o[a];OPv[2*t+1]=pR[t]=I.pin[a];lR[t]=I.l[a];rR[t]=I.r[a];}'
    assert s.count(a) == 1
    s = s.replace(a, a + open(sys.argv[4]).read())
    open(sys.argv[3], 'w').write(s)
