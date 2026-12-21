from pathlib import Path
from statistics import mean,stdev
a=[]
for f in sorted(Path('../../results/official-stack').glob('*.txt')):
 lines=f.read_text().splitlines()
 xs=[float(row.split()[1]) for row in lines[1:] if row and row.split()[0].isdigit()]
 if len(xs)!=25:continue
 score=round(sum(round(v,3) for v in xs),3)
 assert f'{score:.3f}' in lines[0]
 a.append((score,f.stem))
print('Count',len(a),'Best',max(a),'Mean',mean(x for x,_ in a),'SD',stdev(x for x,_ in a))
