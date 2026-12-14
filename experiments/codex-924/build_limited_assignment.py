from pathlib import Path
H=Path(__file__).resolve().parent;R=H.parents[1]
s=(R/'claude-v8/why/tailbeam.cpp').read_text()
s=s.replace('#include <bits/stdc++.h>','''#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <numeric>
#include <vector>
#include <functional>''')
# Retain a feasible assignment dual after stopping Dijkstra at any settled distance.
s=s.replace('static double augment(', 'static int apCap=1000000,apBudget=1000000;\nstatic double augment(')
s=s.replace('int jt=-1;double dT=0;', 'int jt=-1;double dT=0;int steps=0;')
a='scn.push_back(j1);const int i=CM[cj];'
b='if(++steps>=apBudget){dT=dj;apBudget=0;break;}scn.push_back(j1);const int i=CM[cj];'
assert s.count(a)==1;s=s.replace(a,b)
s=s.replace('u[r1]+=dT;\n for(int j0=jt;', 'u[r1]+=dT;apBudget-=steps;\n if(jt<0)return dT;\n for(int j0=jt;')
s=s.replace('if(D0<1)D0=1;', 'if(D0<0)D0=0;')
s=s.replace('const int start=p[D0-1];', 'const int start=D0?p[D0-1]:-1;')
s=s.replace('l[ag[c]]<=D0?Wl(start,ag[c]):-1e7', 'l[ag[c]]<=D0?(start<0?0:Wl(start,ag[c])):-1e7')
s=s.replace('uint64_t un[4]', 'uint64_t un[8]').replace('const int WD=4;if(m>250)', 'const int WD=8;if(m>500)')
s=s.replace('array<uint64_t,4>', 'array<uint64_t,8>').replace('x={0,0,0,0}', 'x={}').replace('tail too long', 'instance too long')
s=s.replace('if((pred[t][0]&s.un[0])|(pred[t][1]&s.un[1])|(pred[t][2]&s.un[2])|(pred[t][3]&s.un[3]))continue;', 'bool ready=true;for(int z=0;z<WD;z++)if(pred[t][z]&s.un[z]){ready=false;break;}if(!ready)continue;')
s=s.replace('uint64_t un[8]={s.un[0],s.un[1],s.un[2],s.un[3]};','uint64_t un[8];memcpy(un,s.un,sizeof un);')
s=s.replace('a.un[0]=un[0];a.un[1]=un[1];a.un[2]=un[2];a.un[3]=un[3];','memcpy(a.un,un,sizeof un);')
s=s.replace('if(full&&sc<=heap.top()){seen[key]=-1;continue;}', 'if(full&&sc<=heap.top())continue;')
# Different dual bounds for the same remaining set are allowed. Keep the strongest
# bound and the best actual prefix, which are independently valid for that set.
a='if(sc>a.sc){a.sc=sc;a.f=c.fch;a.par=c.s;}'
# For simplicity don't merge before repairing. Update afterwards, with its pool.
lo=s.index('   if(it!=seen.end()){');hi=s.index('   // exact:',lo)
s=s[:lo]+s[hi:]
lo=s.index('   if(c1!=t){sCM[c1]=-1;');hi=s.index('   const double sc=c.fch-LAMA*C;',lo)
s=s[:lo]+'''   if(c1>=0&&c1!=t)sCM[c1]=-1;if(r1>=0&&r1!=s.last)sRM[r1]=-1;
   cols.clear();for(int w=0;w<WD;w++){uint64_t bb=un[w];while(bb){cols.push_back((w<<6)+__builtin_ctzll(bb));bb&=bb-1;}}cols.push_back(m);
   apBudget=apCap;
   if(r1>=0&&r1!=s.last)C+=augment(su.data(),sv.data(),sRM.data(),sCM.data(),r1);
   for(int j=0;j<MM&&apBudget>0;j++){int rr=(j+d)%MM;if(sRM[rr]==-1)C+=augment(su.data(),sv.data(),sRM.data(),sCM.data(),rr);}
#ifdef AP_AUDIT
   static int checks=0;if((++checks%127)==0){
    double cc=0;for(int j=0;j<MM;j++)if(sRM[j]!=-2)cc+=su[j];for(int j:cols)cc+=sv[j];if(abs(cc-C)>1e-5)abort();
    for(int i=0;i<MM;i++)if(sRM[i]!=-2){for(int j:cols)if(cost[(size_t)i*MM+j]-su[i]-sv[j]<-1e-6)abort();
      if(sRM[i]>=0&&(sCM[sRM[i]]!=i||abs(cost[(size_t)i*MM+sRM[i]]-su[i]-sv[sRM[i]])>1e-6))abort();}
   }
#endif
   if(it!=seen.end()){
     if(it->second>=0){St&a=nxt[it->second];if(c.fch>a.f){a.f=c.fch;a.par=c.s;}
       if(C>a.C){a.C=C;size_t off=(size_t)a.slot*MM;memcpy(RMp[nz].data()+off,sRM.data(),MM*sizeof(short));memcpy(CMp[nz].data()+off,sCM.data(),MM*sizeof(short));memcpy(up[nz].data()+off,su.data(),MM*sizeof(double));memcpy(vp[nz].data()+off,sv.data(),MM*sizeof(double));}
       a.sc=a.f-LAMA*a.C;
     }continue;
   }
'''+s[hi:]
# With nonidentical bounds, a decreased duplicate score would invalidate the
# heap cutoff; use no duplicate merging for now (each occurrence is distinct).
s=s.replace('auto it=seen.find(key);','auto it=seen.end();')
s=s.replace('vector<vector<pair<int,short>>> hist(m);', 'apCap=getenv("TB_CAP")?atoi(getenv("TB_CAP")):8;\n vector<vector<pair<int,short>>> hist(m);')
# Check actual feasibility/budget before accepting an experimental result.
s=s.replace('if(Gout)*Gout=G;return log(Q+G)-C/B-.002*Er;', 'if(Gout)*Gout=G;if(C>B+.1)return -1e300;vector<int>pos(n);for(int k=0;k<n;k++){pos[q[k]]=k;if(k<l[q[k]]||k>r[q[k]])return -1e300;}for(auto e:E)if(pos[e.first]>pos[e.second])return -1e300;return log(Q+G)-C/B-.002*Er;')
(H/'limited_assignment.cpp').write_text(s)
