from pathlib import Path
root=Path(__file__).resolve().parent/'experiments/codex-920'
s=(root/'fb-original.h').read_text().replace('static double fbHR=0','static double fbAuction=0;\nstatic double fbHR=0')
s=s.replace(' vector<int> pcI,lcC(n,0);',' vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;\n vector<int> pcI,lcC(n,0);')
marker='  props.clear();pm.clear();'
insert='''  if(fbAuction>0&&useH&&hardH){
   fill(auction.begin(),auction.end(),0.f);int samples=min(4,(int)cur.size());
   for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
    fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
    for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
     const short*oc=origOC.data()+(size_t)x*HK;const float*ov=origOV.data()+(size_t)x*HK;int first=-1;float b1=hOF[x],b2=hOF[x];
     for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break;if(placed(s,y))continue;if(first<0){first=y;b1=ov[i];}else{b2=ov[i];break;}}
     if(first>=0){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
    }}
    for(int x=0;x<n;x++)auction[x]+=float(fbAuction/samples)*bidSecond[x];
   }
   vector<pair<float,short>> tmp;tmp.reserve(HK);
   for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origOC[(size_t)x*HK+j];if(y<0)break;tmp.emplace_back(origOV[(size_t)x*HK+j]-auction[y],(short)y);}
    sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t)x*HK+j]=tmp[j].first;hOC[(size_t)x*HK+j]=tmp[j].second;}}
  }
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
s=s.replace('double HIn=0,HOut=0,LIn=0;', 'double HIn=0,HOut=0,LIn=0;')
s=s.replace('      HOut+=b1;', '      HOut+=b1+auction[x];')
s=s.replace('-hwo*hLO[t]', '-hwo*(hLO[t]+auction[t])')
(root/'fb.h').write_text(s)
print('Built layer-reused auction potentials')
