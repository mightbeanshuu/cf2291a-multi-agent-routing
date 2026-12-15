#!/usr/bin/env python3
# p7.py IN OUT : fbGen unrestricted loop trimmed (exact): size_t index, one 16-byte load for (o,q), window word kept
# in a register, first D2 candidates without the found test (second loop only if found < FBKMIN), aG via int.
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:90], s.count(a)); s = s.replace(a, b)
old = 'else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;FBEMIT aO+=o;aP+=q;cnt++;if(cnt>=D2&&found>=FBKMIN)break;}}'
body = ('{while(!bits){if(++w>=WD)goto done;bits=~pl[w];wb=(size_t)w<<6;if(F&2)fw=fm[w];}const unsigned b=(unsigned)__builtin_ctzll(bits);bits&=bits-1;const size_t t=wb+b;const long long*op=OP+2*t;const long long o=op[0],q=op[1],reg=o*aP-q*aO;'
        'bool ok=true;if(F&2)ok=(fw>>b)&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}'
        'if(ok){found++;if(reg<=room){const int gq=(F&1)?(int)aG[t]:0;PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)gq:0.0);PR[np]=reg;PP[np++]=ph|(uint32_t)t;}}'
        'aO+=o;aP+=q;cnt++;')
new = ('else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));size_t wb=(size_t)w<<6;uint64_t fw=(F&2)?fm[w]:0;const uint32_t ph=(uint32_t)pi<<9;'
       'for(;cnt<D2;)' + body + '}if(found<FBKMIN)while(true)' + body + 'if(found>=FBKMIN)break;}}')
rep(old, new)
open(sys.argv[2], 'w').write(s); print('ok', len(s))
