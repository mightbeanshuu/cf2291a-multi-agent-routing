#!/bin/bash
# m2.sh "seeds" "LABEL=BIN [ENV...]" ...   -> per-test (mean of a/b variants) table + official-comparable totals on benchmarks/${SUITE:-mirror3}
# e.g. m2.sh "1 2" "f4=./claude-v8/v8f-4.0" "l=./claude-v8/v8l ROUTE_CB=1"
cd ~/Desktop/codeforces-2291A-multi-agent-routing
D=/private/tmp/claude-501/s/616620035818/scratchpad/m3; mkdir -p $D; P=${P:-6}
SEEDS=($1); shift; CFG=("$@")
for i in "${!CFG[@]}"; do echo "${CFG[$i]#*=}" > $D/c$i; done
for f in benchmarks/${SUITE:-mirror3}/t*.in; do for s in "${SEEDS[@]}"; do for i in "${!CFG[@]}"; do echo "$f $s $i"; done; done; done | \
 xargs -P $P -L1 bash -c 'set -- $0 $1 $2; read -r BIN ENVS < '$D'/c$3; env $ENVS ROUTE_SEED=$2 $BIN < $1 > '$D'/$(basename $1 .in)-$2-$3.out 2>/dev/null'
python3 - "$D" "${#CFG[@]}" "${SEEDS[*]}" "${CFG[@]}" <<'PY'
import sys,subprocess,glob,os,re
D=sys.argv[1];k=int(sys.argv[2]);seeds=sys.argv[3].split();labels=[c.split('=')[0] for c in sys.argv[4:4+k]]
files=sorted(glob.glob('benchmarks/'+os.environ.get('SUITE','mirror3')+'/t*.in'))
per={}
for f in files:
    b=os.path.basename(f)[:-3];t=int(b[1:3])
    for i in range(k):
        for s in seeds:
            out=f'{D}/{b}-{s}-{i}.out'
            r=subprocess.run(['./bin/local_scorer',f,out],capture_output=True,text=True).stdout.strip().split('\n')[-1]
            v=float(re.findall(r'[0-9.]+$',r)[0]) if re.findall(r'[0-9.]+$',r) else 0.0
            per.setdefault((t,i),[]).append(v)
tests=sorted(set(t for t,_ in per))
print('test '+' '.join(f'{l:>9}' for l in labels))
tot=[0]*k
for t in tests:
    vals=[sum(per[(t,i)])/len(per[(t,i)]) for i in range(k)];tot=[a+b for a,b in zip(tot,vals)]
    print(f'#{t:<3} '+' '.join(f'{v:9.4f}' for v in vals))
print('TOTAL'+' '.join(f'{v:9.3f}' for v in tot))
PY
