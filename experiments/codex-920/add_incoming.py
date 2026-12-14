from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'fb.h').read_text()
s=s.replace('static double fbAuction=0;', 'static double fbAuction=0,fbAuctionIn=0;')
s=s.replace('auto origOC=hOC;auto origOV=hOV;', 'auto origOC=hOC;auto origOV=hOV;auto origIC=hIC;auto origIV=hIV;vector<float> auctionIn(n);')
a=s.index('  if(fbAuction>0&&useH&&hardH){')
b=s.index('  props.clear();pm.clear();',a)
s=s[:a]+'''  if((fbAuction>0||fbAuctionIn>0)&&useH&&hardH){
   auto prices=[&](const vector<short>&origC,const vector<float>&origV,const vector<float>&fallback,vector<float>&price,double weight,bool incoming){
    fill(price.begin(),price.end(),0.f);int samples=min(4,(int)cur.size());
    if(weight<=0)return;
    for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
     fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
     for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
      const short*oc=origC.data()+(size_t)x*HK;const float*ov=origV.data()+(size_t)x*HK;int first=-1;float b1=fallback[x],b2=fallback[x];
      for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break;if(placed(s,y)&&!(incoming&&y==s.last))continue;if(first<0){first=y;b1=ov[i];}else{b2=ov[i];break;}}
      if(first>=0){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
     }}
     for(int x=0;x<n;x++)price[x]+=float(weight/samples)*bidSecond[x];
    }
   };
   prices(origOC,origOV,hOF,auction,fbAuction,false);prices(origIC,origIV,hIF,auctionIn,fbAuctionIn,true);
   vector<pair<float,short>> tmp;tmp.reserve(HK);
   auto reprice=[&](const vector<short>&origC,const vector<float>&origV,vector<short>&c,vector<float>&v,const vector<float>&price){
    for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origC[(size_t)x*HK+j];if(y<0)break;tmp.emplace_back(origV[(size_t)x*HK+j]-price[y],(short)y);}
     sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){v[(size_t)x*HK+j]=tmp[j].first;c[(size_t)x*HK+j]=tmp[j].second;}}
   };
   reprice(origOC,origOV,hOC,hOV,auction);reprice(origIC,origIV,hIC,hIV,auctionIn);
  }
'''+s[b:]
s=s.replace('hA1[x]=a1;HIn+=a1;', 'hA1[x]=a1;HIn+=a1+auctionIn[x];')
(root/'fb.h').write_text(s)
d=(root/'beam.cpp').read_text().replace(' fbDag=envd(', ' fbAuctionIn=envd("FB_AUCTION_IN",0);fbDag=envd(')
(root/'beam.cpp').write_text(d)
