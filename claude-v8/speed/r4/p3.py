# p3.py IN OUT : aux arrays in a 2W slot pool; the last surviving child of a parent takes over the parent's slot (no copy)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
rep('vector<uint8_t> xB,yB;vector<float> xF,yF;vector<double> xD,yD;','vector<uint8_t> xB;vector<float> xF;vector<double> xD;vector<int> fr,pc;')
rep('if(inc){xB.resize((size_t)W*AB);yB.resize((size_t)W*AB);xF.resize((size_t)W*n);yF.resize((size_t)W*n);xD.resize((size_t)W*2);yD.resize((size_t)W*2);}',
    'if(inc){xB.resize((size_t)2*W*AB);xF.resize((size_t)2*W*n);xD.resize((size_t)4*W);for(int i=2*W-1;i>0;i--)fr.push_back(i);}')
rep('s.cost=Csm;s.last=-1;s.hist=-1;','s.cost=Csm;s.last=-1;s.hist=0;')
rep('for(size_t i=0;i<cur.size();i++)fullAux(cur[i],xB.data()+i*AB,xF.data()+i*n,xD.data()+i*2,k>0);',
    'for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;fullAux(cur[i],xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);}')
rep('if(inc){aPI=xB.data()+(size_t)pi*AB;aLO=xF.data()+(size_t)pi*n;Hb=fbHT*(xD[(size_t)pi*2]+xD[(size_t)pi*2+1]);}',
    'if(inc){const size_t z=s.hist;aPI=xB.data()+z*AB;aLO=xF.data()+z*n;Hb=fbHT*(xD[z*2]+xD[z*2+1]);}')
rep('for(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;',
    'if(inc){pc.assign(cur.size(),0);for(int id:uniq)pc[props[id].parent]++;for(size_t i=0;i<cur.size();i++)if(!pc[i])fr.push_back(cur[i].hist);}\n'
    'for(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;const bool own=inc&&--pc[q.parent]==0;')
rep('if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;nxt.pop_back();continue;}c.dcrit=(short)d;}\nconst int idx=(int)nxt.size()-1;hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;c.hist=idx;',
    'if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;nxt.pop_back();if(own)fr.push_back(cur[q.parent].hist);continue;}c.dcrit=(short)d;}\nconst int idx=(int)nxt.size()-1;hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;')
rep('if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);uint8_t*b=yB.data()+(size_t)idx*AB;float*lo=yF.data()+(size_t)idx*n;double*d=yD.data()+(size_t)idx*2;\n'
    '{const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+(size_t)q.parent*AB;memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+(size_t)q.parent*n+m0,ml*sizeof(float));}}d[0]=xD[(size_t)q.parent*2];d[1]=xD[(size_t)q.parent*2+1];updAux(c,t,b,lo,d,o);}',
    'if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);const size_t z0=cur[q.parent].hist;size_t z=z0;if(!own){z=fr.back();fr.pop_back();}c.hist=(int)z;uint8_t*b=xB.data()+z*AB;float*lo=xF.data()+z*n;double*d=xD.data()+z*2;\n'
    'if(!own){const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+z0*AB;memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+z0*n+m0,ml*sizeof(float));}d[0]=xD[z0*2];d[1]=xD[z0*2+1];}updAux(c,t,b,lo,d,o);}')
rep('cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}','cur.swap(nxt);')
open(sys.argv[2],'w').write(s)
