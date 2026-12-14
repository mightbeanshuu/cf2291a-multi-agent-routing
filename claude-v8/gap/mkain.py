#!/usr/bin/env python3
# mkain.py SRC OUT : in-side auction prices for the lookahead (env AIN=w enables with weight w; sparse only unless AINALL)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,('NF',a[:70],s.count(a))
    s=s.replace(a,b)
rep('  int n,HK,H1,WD;\n','  int n,HK,H1,WD;\n  const float*aci;\n')
# fbFull: add price of every unplaced x to A
rep('''      else A+=r.h;''','''      else A+=r.h;
      A+=X.aci[x];''')
# fbUpd: placing t removes its price
rep('''    d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)];''','''    d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)]+X.aci[t];''')
rep('''  vector<float>auction(n),bidMax(n),bidSecond(n);
  auto origOC=hOC;
  auto origOV=hOV;''','''  vector<float>auction(n),bidMax(n),bidSecond(n),aucIn(n,0.f);
  auto origOC=hOC;
  auto origOV=hOV;
  auto origIC=hIC;
  auto origIV=hIV;
  const double ainW=fbAIN;''')
rep('''q=max(q,qB[x]+m+fabs(auction[x]));''','''q=max(q,qB[x]+m+fabs(auction[x])+fabs(aucIn[x]));''')
rep('''xg[x]=(short)(Q(auction[x])+qV[(size_t)x*H1]);''','''xg[x]=(short)(Q(auction[x])+Q(aucIn[x])+qV[(size_t)x*H1]);''')
rep('''qV.data(),qO.data(),qF.data(),q,n,HK,H1,WD}''','''qV.data(),qO.data(),qF.data(),q,n,HK,H1,WD,aucIn.data()}''')
# in-side auction after the out-side re-sort
rep('''        for(int j=0;j<(int)tmp.size();j++){
          hOV[(size_t) x*HK+j]=tmp[j].first;
          hOC[(size_t) x*HK+j]=tmp[j].second;
        }
      }
    }''','''        for(int j=0;j<(int)tmp.size();j++){
          hOV[(size_t) x*HK+j]=tmp[j].first;
          hOC[(size_t) x*HK+j]=tmp[j].second;
        }
      }
      if(ainW>0){
        fill(aucIn.begin(),aucIn.end(),0.f);
        const int samples=min(4,(int)cur.size());
        vector<float>inc2(n);
        for(int iteration=0;iteration<fbAuctionIterations;iteration++){
          fill(inc2.begin(),inc2.end(),0.f);
          for(int si=0;si<samples;si++){
            const St&s=cur[(size_t) si*cur.size()/samples];
            fill(bidMax.begin(),bidMax.end(),0.f);
            fill(bidSecond.begin(),bidSecond.end(),0.f);
            for(int ww=s.minRank>>6;ww<WD;ww++){
              uint64_t bb=~s.pl[ww];
              while(bb){
                int x=(ww<<6)+__builtin_ctzll(bb);
                bb&=bb-1;
                const short*ic=origIC.data()+(size_t) x*HK;
                const float*iv=origIV.data()+(size_t) x*HK;
                int first=-1;
                float b1=-1e10f,b2=-1e10f;
                for(int i=0;i<HK;i++){
                  int y=ic[i];
                  if(y<0)break;
                  if(placed(s,y))continue;
                  float v=iv[i]-aucIn[y];
                  if(v>b1){b2=b1;b1=v;first=y;}
                  else b2=max(b2,v);
                }
                if(first>=0&&b2>-1e9f){
                  float gap=max(0.f,b1-b2);
                  if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}
                  else bidSecond[first]=max(bidSecond[first],gap);
                }
              }
            }
            for(int x=0;x<n;x++)inc2[x]+=float(ainW/samples)*bidSecond[x];
          }
          for(int x=0;x<n;x++)aucIn[x]+=inc2[x];
        }
        vector<pair<float,short>>tmp2;
        for(int x=0;x<n;x++){
          tmp2.clear();
          for(int j=0;j<HK;j++){
            int y=origIC[(size_t) x*HK+j];
            if(y<0)break;
            tmp2.emplace_back(origIV[(size_t) x*HK+j]-aucIn[y],(short)y);
          }
          sort(tmp2.begin(),tmp2.end(),[](auto a,auto b){return a.first>b.first;});
          for(int j=0;j<(int)tmp2.size();j++){
            hIV[(size_t) x*HK+j]=tmp2[j].first;
            hIC[(size_t) x*HK+j]=tmp2[j].second;
            hV[(size_t) x*H1+j]=tmp2[j].first;
          }
          if(!tmp2.empty())hV[(size_t) x*H1+HK]=min(hIF[x],tmp2.back().first);
        }
      }
    }''')
rep('''      if(k==0)buildRev(hIC,rIs,rIx,rIi,1);''','''      if(k==0||ainW>0)buildRev(hIC,rIs,rIx,rIi,1);''')
rep('static double fbSoft=0,fbWavg=0;','static double fbSoft=0,fbWavg=0;static double fbAIN=0;')
rep('''        fbRd=rd;
        const double tr0=elapsed();''','''        fbAIN=((getenv("AIN")&&spIid)||getenv("AINALL"))?atof(getenv("AIN")?getenv("AIN"):getenv("AINALL")):0;
        fbRd=rd;
        const double tr0=elapsed();''')
rep('''      fbSL=0;
      fbRd=7;''','''      fbSL=0;fbAIN=0;
      fbRd=7;''')
open(sys.argv[2],'w').write(s)
