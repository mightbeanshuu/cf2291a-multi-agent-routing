from pathlib import Path
import json
H=Path(__file__).resolve().parent;D=H.parents[1]/'results/c925-cost2'
r=json.loads((D/'fit.json').read_text())[1];w=r['coefficients'];assert r['features']==['pm','prefix_value','neg_cost','incoming','outgoing']
s=(H/'control.cpp').read_text()
a='static double fbAuction=0;';assert s.count(a)==1;s=s.replace(a,'static double mcWeight=0;static int mcDepth=0,mcEnd=100;'+a)
a='const bool spIid=sparseGain&&!pathFam;';assert s.count(a)==1;s=s.replace(a,a+'mcWeight=spIid&&getenv("MC_WEIGHT")?atof(getenv("MC_WEIGHT")):0;mcDepth=getenv("MC_DEPTH")?atoi(getenv("MC_DEPTH")):0;mcEnd=getenv("MC_END")?atoi(getenv("MC_END")):100;')
a='uniq.clear();';assert s.count(a)==1
s=s.replace(a,'''if(inc&&mcWeight&&fbRd<7&&k*100>=mcDepth*n&&k*100<mcEnd*n){
 const double coeff[]={'''+','.join(format(x,'.17g') for x in w)+'''};
 for(int id:sel){const FBQ q=fbQ(props[id]);const St&s=cur[q.parent];
 double incv=hV[(size_t)q.t*H1+fbNx(s.pl,hIC.data()+(size_t)q.t*HK,0,HK)];
 double ai=xD[s.hist*2]-incv,ao=xD[s.hist*2+1]-xF[(size_t)s.hist*n+q.t]*X.q+incv;
 double pv=s.val+(s.last>=0?Wt[(size_t)s.last*n+q.t]:0),cost=(s.cost+pr[id])/(double)I.B;
 double raw=pm[id]+pOff,pred=coeff[0]*raw+coeff[1]*pv-coeff[2]*cost+coeff[3]*ai+coeff[4]*ao;
 pm[id]+=mcWeight*(pred-raw);
 }
}
uniq.clear();''')
(H/'rank-cost.cpp').write_text(s)
print('coefficients',w)
