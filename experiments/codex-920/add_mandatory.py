from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'fb-iterative.h').read_text().replace('static bool fbDag=false;', 'static bool fbDag=false;static bool fbMandatory=false;')
marker='  vector<vector<uint64_t>> back(n,vector<uint64_t>(WD,0));'
insert='''  if(fbMandatory)for(int t=0;t<n;t++)for(int u=0;u<t;u++)if((reach[t][u>>6]>>(u&63))&1)pRg[t]+=(double)(oR[t]*pR[u]-pR[t]*oR[u]);
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
(root/'fb-iterative.h').write_text(s)
d=(root/'beam-iterative.cpp').read_text().replace(' fbAuctionIterations=', ' fbMandatory=envd("FB_MANDATORY",0)>0;fbAuctionIterations=')
(root/'beam-iterative.cpp').write_text(d)
