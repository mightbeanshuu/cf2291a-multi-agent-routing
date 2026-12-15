#!/usr/bin/env python3
# p2.py IN OUT : fbGen unrestricted path: first D2 candidates in a branch-free loop (no found/limit test per
# candidate, unconditional stores + conditional np advance); the original loop continues only if found < FBKMIN.
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)
old = 'else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));while(true){'
new = ('else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));'
       'while(cnt<D2){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;'
       'const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;bool ok=true;if(F&2)ok=(fm[t>>6]>>(t&63))&1;'
       'if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}found+=ok;'
       'PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np]=(uint32_t)pi<<9|t;np+=ok&(reg<=room);'
       'aO+=o;aP+=q;cnt++;}if(found>=FBKMIN)goto done;'
       'while(true){')
rep(old, new)
open(sys.argv[2], 'w').write(s)
print('ok', len(s))
