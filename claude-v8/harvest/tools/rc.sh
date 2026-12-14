# rc.sh NAME SID "tokens" : snapshot best.json, run rec.py, print new bests
H=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
S=/private/tmp/claude-501/s/186097679983/scratchpad
cp $H/best.json $S/best_prev.json
cd $H && python3 rec.py "$1" "$2" "$3" | head -1
python3 - <<PY
import json
a=json.load(open('$S/best_prev.json'));b=json.load(open('$H/best.json'))
print('NEW:',' '.join('#%s +%.4f'%(k,b[k][0]-a.get(k,[0])[0]) for k in sorted(b,key=int) if k not in a or b[k][0]>a[k][0]+1e-9) or 'none')
PY
python3 -c "
import sys
s=[x.split(':') for x in sys.argv[1].split()]
f=[f[0]+'('+f[2]+'ms)' for f in s if int(f[0]) not in (6,7,13,16,19,20,24) and int(f[2])>=4590]
print('SLOW-WIDENED:',' '.join(f) if f else 'none')" "$3"
