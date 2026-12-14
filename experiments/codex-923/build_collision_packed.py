from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'collision-parent.h').read_text()
old=(HERE/'collision_cache.h').read_text();new=(HERE/'collision_packed.h').read_text()
assert s.count(old)==1;s=s.replace(old,new)
a='for(int x=0;x<n;x++){if(c.cp.maximum[side][x]!=cc.maximum[side][x])abort();if(!placed(c,x)&&(c.cp.first[side][x]!=cc.first[side][x]||c.cp.second[side][x]!=cc.second[side][x]))abort();}'
b='for(int x=0;x<n;x++)if(!placed(c,x)&&c.cp.choices[side][x]!=cc.choices[side][x])abort();'
assert s.count(a)==1;s=s.replace(a,b)
s=s.replace('const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return {};','const int n=I.n,WD=(n+63)>>6;if(n<2||n>512||fbHK>15)return {};')
(HERE/'collision-packed.h').write_text(s)
(HERE/'collision-packed.cpp').write_text((HERE/'collision-parent.cpp').read_text().replace('collision-parent.h','collision-packed.h'))
