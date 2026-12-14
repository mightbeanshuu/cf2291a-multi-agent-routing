from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'fb-dag.h').read_text().replace('static double fbAuction=0;', 'static double fbAuction=0;static int fbAuctionIterations=1;')
a=s.index('   for(int si=0;si<samples;si++){');b=s.index('   vector<pair<float,short>> tmp;',a)
s=s[:a]+'''   vector<float> increments(n);
   for(int iteration=0;iteration<fbAuctionIterations;iteration++){
    fill(increments.begin(),increments.end(),0.f);
    for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
     fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
     for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
      const short*oc=origOC.data()+(size_t)x*HK;const float*ov=origOV.data()+(size_t)x*HK;int first=-1;float b1=-1e10f,b2=-1e10f;
      for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break;if(placed(s,y))continue;float v=ov[i]-auction[y];if(v>b1){b2=b1;b1=v;first=y;}else b2=max(b2,v);}
      if(first>=0&&b2> -1e9f){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
     }}
     for(int x=0;x<n;x++)increments[x]+=float(fbAuction/samples)*bidSecond[x];
    }
    for(int x=0;x<n;x++)auction[x]+=increments[x];
   }
'''+s[b:]
(root/'fb-iterative.h').write_text(s)
d=(root/'beam.cpp').read_text().replace('#include "fb.h"','#include "fb-iterative.h"')
d=d.replace(' fbAuctionIn=envd("FB_AUCTION_IN",0);',' fbAuctionIterations=(int)envd("FB_AUCTION_ITER",1);')
(root/'beam-iterative.cpp').write_text(d)
