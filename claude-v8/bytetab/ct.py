#!/usr/bin/env python3
# ct.py IN_h.cpp OUT.cpp : count restricted-gen gap stats (stderr "CT eligible samewordgaps placedbits nzbytes multiwordgaps mwplaced mwnzbytes")
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:60],s.count(a));s=s.replace(a,b)
rep('typedef uint32_t U4;','typedef uint32_t U4;static long long gCT[8];static inline int nzb(uint64_t x){int c=0;for(int i=0;i<8;i++)c+=((x>>(8*i))&255)!=0;return c;}')
rep('if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));while(x){','gCT[0]++;if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));gCT[1]++;gCT[2]+=__builtin_popcountll(x);gCT[3]+=nzb(x);while(x){')
rep('else for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){',
    'else{gCT[4]++;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;gCT[5]+=__builtin_popcountll(x);gCT[6]+=nzb(x);while(x){')
rep('aO-=oR[y];aP-=pR[y];cnt--;}}if(cnt>=D2&&Kq3>=FBKMIN)goto done;','aO-=oR[y];aP-=pR[y];cnt--;}}}if(cnt>=D2&&Kq3>=FBKMIN)goto done;')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f\\n",fbSecUsed);fprintf(stderr,"CT %lld %lld %lld %lld %lld %lld %lld\\n",gCT[0],gCT[1],gCT[2],gCT[3],gCT[4],gCT[5],gCT[6]);')
open(sys.argv[2],'w').write(s)
