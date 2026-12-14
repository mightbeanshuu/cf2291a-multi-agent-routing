from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'fb-original.h').read_text()
s=s.replace('static double fbHR=0', 'static double fbAuction=0;\nstatic double fbHR=0')
s=s.replace(' vector<int> pcI,lcC(n,0);', ' vector<float> auction(n),bidMax(n),bidSecond(n);\n vector<int> pcI,lcC(n,0);')
marker='   double Hb=0;'
insert='''   double auctionSum=0;
   if(fbAuction>0&&useH&&hardH){
    fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
    for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
     const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;int first=-1;float b1=hOF[x],b2=hOF[x];
     for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break;if(placed(s,y))continue;if(first<0){first=y;b1=ov[i];}else{b2=ov[i];break;}}
     if(first>=0){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
    }}
    for(int x=0;x<n;x++){auction[x]=float(fbAuction)*bidSecond[x];auctionSum+=auction[x];}
   }else fill(auction.begin(),auction.end(),0.f);
'''
assert s.count(marker)==1
s=s.replace(marker,insert+marker)
a=s.index('      const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;float b1=hOF[x],b2=hOF[x];int s1=-1;i=0;')
b=s.index('      HOut+=b1;',a)
s=s[:a]+'''      const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;float b1=hOF[x],b2=hOF[x];int s1=-1;i=0;
      for(;i<HK;i++){int y=oc[i];if(y<0||ov[i]<=b2)break;if(placed(s,y))continue;float v=ov[i]-auction[y];
       if(v>b1){b2=b1;b1=v;s1=y;}else if(v>b2)b2=v;}
      if(s1>=0)hLO[s1]+=b1-b2;
'''+s[b:]
s=s.replace('Hb=fbHT*(HIn-LIn+HOut);', 'Hb=fbHT*(HIn-LIn+HOut+auctionSum);')
s=s.replace('-hwo*hLO[t]', '-hwo*(hLO[t]+auction[t])')
(root/'fb.h').write_text(s)
d=(root/'beam.cpp').read_text().replace(' fbHT=envd(', ' fbAuction=envd("FB_AUCTION",0);fbHT=envd(')
(root/'beam.cpp').write_text(d)
print('Built auction-bound experimental header')
