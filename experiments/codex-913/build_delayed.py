from pathlib import Path
H=Path(__file__).resolve().parent
s=(H/'temporal_beam.h').read_text()
old='using namespace std;\nconst int n=I.n,WD=(n+63)>>6;'
assert s.count(old)==1
s=s.replace(old,'''using namespace std;
const int nominalWidth=W;
const double ratio=getenv("DELAY_RATIO")?atof(getenv("DELAY_RATIO")):1;
const int phase=getenv("DELAY_PHASE")?atoi(getenv("DELAY_PHASE")):0;
const int narrow=max(1,(int)round(2*nominalWidth/(1+ratio)));
W=max(nominalWidth,2*nominalWidth-narrow);
const int n=I.n,WD=(n+63)>>6;''')
old='for(int k=0;k<n;k++){\nif(timeUp())'
assert s.count(old)==1
s=s.replace(old,'''for(int k=0;k<n;k++){
if(ratio>1&&!ctl&&!sprint)We=((k+phase)&1)?narrow:W;
if(timeUp())''')
(H/'delayed_beam.h').write_text(s)
probe=(H/'beam_probe.cpp').read_text().replace('"temporal_beam.h"','"delayed_beam.h"')
(H/'delayed_probe.cpp').write_text(probe)
