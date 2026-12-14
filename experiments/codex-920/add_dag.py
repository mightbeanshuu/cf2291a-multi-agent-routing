from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'fb.h').read_text()
s=s.replace('static double fbAuction=0;', 'static double fbAuction=0;static bool fbDag=false;')
marker=' const bool useH=fbHT>0;'
insert=''' vector<unsigned char> adjacency((size_t)n*n,1);
 if(fbDag&&I.preds){vector<vector<uint64_t>> reach(n,vector<uint64_t>(WD,0));
  for(int v=0;v<n;v++)for(int u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);
  for(int z=0;z<n;z++)for(int x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)for(int w=0;w<WD;w++)reach[x][w]|=reach[z][w];
  vector<vector<uint64_t>> back(n,vector<uint64_t>(WD,0));for(int x=0;x<n;x++)for(int y=0;y<n;y++)if((reach[x][y>>6]>>(y&63))&1)back[y][x>>6]|=1ULL<<(x&63);
  for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=!((reach[y][x>>6]>>(x&63))&1);for(int w=0;ok&&w<WD;w++)if(reach[x][w]&back[y][w])ok=false;adjacency[(size_t)x*n+y]=ok;}
 }
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
s=s.replace('y!=x&&abs(y-x)<=fbHB&&lR[y]+1<=rR[x]', 'y!=x&&adjacency[(size_t)y*n+x]&&abs(y-x)<=fbHB&&lR[y]+1<=rR[x]')
s=s.replace('y!=x&&abs(y-x)<=fbHB&&lR[x]+1<=rR[y]', 'y!=x&&adjacency[(size_t)x*n+y]&&abs(y-x)<=fbHB&&lR[x]+1<=rR[y]')
(root/'fb.h').write_text(s)
d=(root/'beam.cpp').read_text().replace(' fbAuction=envd(', ' fbDag=envd("FB_DAG",0)>0;fbAuction=envd(')
(root/'beam.cpp').write_text(d)
