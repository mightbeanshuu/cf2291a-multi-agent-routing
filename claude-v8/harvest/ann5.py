#!/usr/bin/env python3
"""ann5.py R: clustered #6/#19 keep their banked annealer rows exactly."""
import json
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest'
best={int(k):v for k,v in json.load(open(H+'/best.json')).items()}
import sys,subprocess,random
R=int(sys.argv[1]);rg=random.Random(R*31)
d={int(x.split(':')[0]):x for x in subprocess.check_output(['python3',H+'/ann4.py',str(R)]).decode().split()}
redo=rg.choice([6,19]) if rg.random()<.5 else None
print(' '.join(d[t] if t==redo else '%d:'%t+':'.join(str(v) for v in best[t][1]) for t in (6,19)))
