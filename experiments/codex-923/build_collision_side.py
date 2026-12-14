from pathlib import Path
HERE=Path(__file__).resolve().parent
for side,name in enumerate(['incoming','outgoing']):
    s=(HERE/'collision-packed.h').read_text()
    s=s.replace('choices[2][512]','choices[1][512]').replace('choices[side]','choices[0]')
    s=s.replace('for(int side=0;side<2;side++)',f'for(int side={side};side<{side+1};side++)')
    a='static void cpBuild(const FBX&X,const uint64_t*pl,CPCache&c){'
    assert s.count(a)==1;s=s.replace(a,a+'c.penalty[0]=c.penalty[1]=0;')
    (HERE/f'collision-{name}.h').write_text(s)
    d=(HERE/'collision-packed.cpp').read_text().replace('collision-packed.h',f'collision-{name}.h')
    (HERE/f'collision-{name}.cpp').write_text(d)
