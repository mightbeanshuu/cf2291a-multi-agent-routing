#!/usr/bin/env python3
# rel.py IN OUT AG SL : hardcode the approx winners into an hr1-family source (no env reads).
#  AG = auction/fbFull period (hr1 8); SL = one-pass selection target/cap multiplier (0 = off)
import sys
src=open(sys.argv[1]).read(); AG=sys.argv[3]; SL=float(sys.argv[4])
def rep(s,a,b,c=1):
    assert s.count(a)==c,(a,s.count(a)); return s.replace(a,b)
src=rep(src,'static int fbInc=1,fbAG=8;','static int fbInc=1,fbAG=%s;'%AG)
src=rep(src,'fbAuction=1.0;fbAG=8;}','fbAuction=1.0;fbAG=%s;}'%AG)
if SL>0:
    src=rep(src,'size_t want=(size_t) min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);',
                'size_t want=(size_t) min<double>(samp.size()-1,samp.size()*(%g*We/(double)P));'%SL)
    src=rep(src,'if((int)sel.size()<W2e){sel.resize(P);','if((int)sel.size()<.9*We){sel.resize(P);')
    src=rep(src,'if((int)uniq.size()>We){nth_element(uniq. begin(),uniq. begin()+We,','const int Wu=min(W,int(%g*We));if((int)uniq.size()>Wu){nth_element(uniq. begin(),uniq. begin()+Wu,'%SL)
    src=rep(src,'uniq.resize(We);}','uniq.resize(Wu);}')
open(sys.argv[2],'w').write(src)
