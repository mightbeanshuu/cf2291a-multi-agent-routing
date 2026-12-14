# SWAR popcount in computeD (GCC without -mpopcnt turns __builtin_popcountll into a libgcc call)
import sys
s=open(sys.argv[1]).read()
a='pc+=__builtin_popcountll(x);'
assert s.count(a)==1
s=s.replace(a,'x-=(x>>1)&0x5555555555555555ULL;x=(x&0x3333333333333333ULL)+((x>>2)&0x3333333333333333ULL);pc+=(int)((((x+(x>>4))&0x0F0F0F0F0F0F0F0FULL)*0x0101010101010101ULL)>>56);')
open(sys.argv[2],'w').write(s)
