#!/usr/bin/env python3
"""leadprof.py: profile leaders' submissions (score vs memory, time, over time)."""
import json,glob,statistics as st

def load(f):
    d=json.load(open(f))
    r=d.get('result',d)
    return [s for s in r if s.get('points') is not None]

def corr(x,y):
    if len(x)<3: return 0.0
    mx,my=st.mean(x),st.mean(y)
    sx=(sum((a-mx)**2 for a in x)/len(x))**.5
    sy=(sum((b-my)**2 for b in y)/len(y))**.5
    if sx==0 or sy==0: return 0.0
    return sum((a-mx)*(b-my) for a,b in zip(x,y))/len(x)/sx/sy

for f in sorted(glob.glob('st_*.json')):
    S=load(f)
    if not S: continue
    h=S[0]['author']['members'][0]['handle']
    pts=[s['points'] for s in S]
    mem=[s.get('memoryConsumedBytes',0)/1e6 for s in S]
    ms=[s.get('timeConsumedMillis',0) for s in S]
    lang=S[-1].get('programmingLanguage','?')
    n=len(S)
    print(f"{h:14s} n={n:4d} lang={lang[:18]:18s} best={max(pts):8.3f} med={st.median(pts):8.3f} "
          f"p10={sorted(pts)[n//10]:8.3f} p90={sorted(pts)[9*n//10]:7.3f}")
    print(f"   mem MB: med {st.median(mem):6.1f} min {min(mem):5.1f} max {max(mem):6.1f} | ms med {st.median(ms):5.0f} max {max(ms):5.0f}"
          f" | corr(pt,mem) {corr(pts,mem):+.2f} corr(pt,ms) {corr(pts,ms):+.2f}")
    # top-10 by points vs their memory/time
    top=sorted(S,key=lambda s:-s['points'])[:8]
    print("   top8: "+" ".join(f"{t['points']:.1f}@{t.get('memoryConsumedBytes',0)/1e6:.0f}MB/{t.get('timeConsumedMillis',0)}ms" for t in top))
