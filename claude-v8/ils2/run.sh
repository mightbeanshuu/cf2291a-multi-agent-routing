#!/bin/bash
# usage: run.sh BIN TAG [warm]   (env vars passed through) -> prints table, mean ratio vs base
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
D=$ROOT/claude-v8/ils2
BIN=$(cd $(dirname $1); pwd)/$(basename $1); TAG=$2; WARM=$3; TLV=${TLV:-4.6}
mkdir -p $D/out/$TAG
cat $D/${TESTS:-tests.txt} | xargs -P 2 -n 1 $D/one.sh $BIN $TAG "$WARM"
python3 - $TAG <<'PY'
import subprocess,sys,re,math
tag=sys.argv[1]; R="/Users/mac/Desktop/codeforces-2291A-multi-agent-routing"; D=R+"/claude-v8/ils2"
rs=[]
for f in open(D+"/"+__import__("os").environ.get("TESTS","tests.txt")).read().split():
    n=f.replace("benchmarks/","").replace("/","_").replace(".in","")
    def sc(o):
        s=subprocess.run([R+"/bin/local_scorer",R+"/"+f,o],capture_output=True,text=True).stdout
        m=re.search(r"points: ([\d.]+)",s); return float(m.group(1)) if m else 0.0
    b=sc(D+"/base/"+n+".out"); a=sc(D+"/out/"+tag+"/"+n+".out")
    e=open(D+"/out/"+tag+"/"+n+".err").read().strip().split("\n")[-1]
    it=re.search(r"it=(\d+)",e); 
    rs.append(a/b); print(f"{n:14s} base {b:9.4f} ils {a:9.4f} ratio {a/b:.5f} it={it.group(1) if it else '?'}")
print(f"{tag}: mean ratio {sum(rs)/len(rs):.5f}  ")
PY
