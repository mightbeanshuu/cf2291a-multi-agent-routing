from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/compact/c5.cpp').read_text()
s=s[:s.index('typedef unsigned long long ull;')]
s=s.replace('static double fbAuction=0;', 'static std::vector<unsigned char> fbArcUnion;\nstatic double fbAuction=0;')
a='const bool useH=fbHT>0;'
s=s.replace(a,'''if(!fbArcUnion.empty())for(int a=0;a<n;a++)for(int b=0;b<n;b++)adjacency[(size_t)a*n+b]&=fbArcUnion[(size_t)sm[a]*n+sm[b]];
vector<uint64_t> unionMask((size_t)n*WD);
if(!fbArcUnion.empty())for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(fbArcUnion[(size_t)sm[a]*n+sm[b]])unionMask[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);
'''+a)
a='const bool R=restricted||useF;const int F='
b='''const bool R=restricted||useF||(!fbArcUnion.empty()&&last>=0);
const uint64_t*emitMask=R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr;uint64_t filtered[8];
if(!fbArcUnion.empty()&&last>=0){for(int w=0;w<WD;w++)filtered[w]=emitMask[w]&unionMask[(size_t)last*WD+w];emitMask=filtered;}
const int F='''
assert s.count(a)==1;s=s.replace(a,b)
a='R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()'
assert s.count(a)==1;s=s.replace(a,'emitMask,FM.data()')
(HERE/'union.h').write_text(s)
d=(ROOT/'experiments/codex-922/backup.cpp').read_text().replace('backup.h','union.h').replace('#include <iostream>','#include <iostream>\n#include <fstream>\n#include <string>')
d=d.replace('fbBackup=setting("DB_WEIGHT",0);fbBackupSide=setting("DB_SIDE",3);','')
d=d.replace('clock_t start=clock();',r'''if(const char*list=getenv("DB_PARENTS")){fbArcUnion.assign((size_t)n*n,0);ifstream file(list);string path;while(getline(file,path)){if(path.empty())continue;ifstream p(path);vector<int>a(n);for(int&i:a){p>>i;--i;if(i<0||i>=n)return 4;}for(int i=1;i<n;i++)fbArcUnion[(size_t)a[i-1]*n+a[i]]=1;}}
clock_t start=clock();''')
(HERE/'union.cpp').write_text(d)

