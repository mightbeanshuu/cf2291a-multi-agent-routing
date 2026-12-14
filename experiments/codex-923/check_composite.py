"""Compare the merged-block cost formula with exhaustive block permutations."""
from pathlib import Path
from itertools import permutations
from functools import cmp_to_key
import random,json
rng=random.Random(92313);checked=0
def order_cost(blocks):
    so=0;cost=0
    for o,p in blocks:cost+=so*p;so+=o
    return cost
def optimal(blocks):return min(order_cost(p) for p in permutations(blocks))
cmp=cmp_to_key(lambda a,b:(a[0]*b[1]>b[0]*a[1])-(a[0]*b[1]<b[0]*a[1]))
for trial in range(100):
    all_blocks=sorted([(rng.randrange(0,40),rng.randrange(1,20)) for _ in range(6)],key=cmp)
    split=rng.randrange(1,5);current=all_blocks[:split];future=all_blocks[split:]
    old=optimal(all_blocks)
    for j,f in enumerate(current):
        for y in range(len(future)):
            oy,py=future[y];fo,fp=f;merged=(fo+oy,fp+py)
            others=[v for i,v in enumerate(current) if i!=j]+[v for i,v in enumerate(future) if i!=y]
            # Independent oracle chooses every possible ordering of the composite blocks.
            after=optimal(others+[merged])
            qf=next((i for i,b in enumerate(current) if b[0]*merged[1]>=merged[0]*b[1]),len(current))
            qy=next((i for i,b in enumerate(future) if b[0]*merged[1]>=merged[0]*b[1]),len(future))
            before_o=sum(b[0] for b in current[:qf])+sum(b[0] for b in future[:qy])-(fo if j<qf else 0)-(oy if y<qy else 0)
            after_p=sum(b[1] for b in current[qf:])+sum(b[1] for b in future[qy:])-(fp if j>=qf else 0)-(py if y>=qy else 0)
            old_f=fo*(sum(b[1] for b in current[j+1:])+sum(b[1] for b in future))+fp*sum(b[0] for b in current[:j])
            old_y=oy*sum(b[1] for b in future[y+1:])+py*(sum(b[0] for b in current)+sum(b[0] for b in future[:y]))
            for internal in [fo*py,oy*fp]:
                predicted=internal-old_f-old_y+fo*py+before_o*merged[1]+merged[0]*after_p
                assert predicted==after+internal-old,(trial,j,y,predicted,after+internal-old)
                assert predicted>=0
                checked+=1
dest=Path(__file__).resolve().parents[2]/'results/c923-composite-check';dest.mkdir(exist_ok=True)
(dest/'summary.json').write_text(json.dumps(dict(exhaustive_checks=checked,passed=True),indent=2))
print(checked,'exact merged-block cost checks passed.')
