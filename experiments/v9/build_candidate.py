"""Reproducible candidate from the locally recorded 887.737-point source."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
source=(ROOT/'releases/v8l-c3/submission.cpp').read_text()
(ROOT/'solver-v8-reference.cpp').write_text(source)
source=source.replace('  // Beam search can move',
    '  double holeSeconds=getenv("ROUTE_HOLE_SECONDS")?atof(getenv("ROUTE_HOLE_SECONDS")):.6;\n'
    '  long long holeTrials=0,holeGains=0;\n  // Beam search can move',1)
source=source.replace('double deadline=limit-min(.12,limit*.08);',
    'double deadline=limit-min(max(.12,holeSeconds),limit*.25);',1)
marker='  // Optimize short consecutive windows by subset DP.'
source=source.replace(marker,(ROOT/'experiments/v9/holes.inc').read_text()+'\n'+marker,1)
# Keep telemetry local to the search block; stdout remains the permutation only.
source=source.replace('  // Finish with systematic relocation descent.',
    '  if(getenv("ROUTE_DIAG"))cerr<<"holes "<<holeTrials<<" gains "<<holeGains<<"\\n";\n'
    '  // Finish with systematic relocation descent.',1)
(ROOT/'solver-v9-holes.cpp').write_text(source)
print('Built solver-v9-holes.cpp from releases/v8l-c3/submission.cpp')
