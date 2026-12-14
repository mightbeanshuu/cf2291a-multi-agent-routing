#!/usr/bin/env python3
"""Independent statement-based judge. Not the official Codeforces scorer."""
import argparse, json, math, re
from pathlib import Path

def read_instance(path):
    t=iter(Path(path).read_text().split())
    n,L,B=int(next(t)),int(next(t)),int(next(t))
    agents=[(float(next(t)),int(next(t)),int(next(t)),int(next(t))) for _ in range(n)]
    S=[[float(next(t)) for _ in range(n)] for _ in range(n)]
    R=[[float(next(t)) for _ in range(n)] for _ in range(n)]
    edges=[(int(next(t))-1,int(next(t))-1) for _ in range(int(next(t)))]
    windows=[(int(next(t))-1,int(next(t))-1) for _ in range(n)]
    if next(t,None) is not None: raise ValueError('extra instance tokens')
    return dict(n=n,L=L,B=B,agents=agents,S=S,R=R,edges=edges,windows=windows)

def judge(d,text):
    def bad(reason):return dict(valid=False,score=0.0,reason=reason)
    # Only ASCII whitespace is an output separator in the statement.
    tok=re.split(r'[ \t\r\n\v\f]+',text.strip(' \t\r\n\v\f'))
    if len(tok)!=d['n']:return bad('wrong token count')
    if any(re.fullmatch(r'[0-9]{1,10}',x) is None for x in tok):return bad('invalid integer syntax')
    a=[int(x)-1 for x in tok];n=d['n']
    if sorted(a)!=list(range(n)):return bad('not a permutation')
    pos=[0]*n
    for k,u in enumerate(a):pos[u]=k
    for u,v in d['edges']:
        if pos[u]>=pos[v]:return bad('precedence violation')
    for u,(l,r) in enumerate(d['windows']):
        if not l<=pos[u]<=r:return bad('position interval violation')
    cost=0;tokens=d['L'];G=E=0
    for k,u in enumerate(a):
        q,o,pi,po=d['agents'][u];cost+=pi*tokens+po*o;tokens+=o
        if k:G+=d['S'][a[k-1]][u];E+=d['R'][a[k-1]][u]
    if cost>d['B']:return dict(**bad('budget violation'),cost=cost,budget=d['B'])
    Q=sum(x[0] for x in d['agents']);U=Q+100*(n-1)
    score=100*((Q+G)/U if U else 1)*math.exp(-cost/d['B']-.002*E)
    return dict(valid=True,score=score,cost=cost,budget=d['B'],Q=Q,G=G,E=E)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('instance');p.add_argument('output');a=p.parse_args()
    result=judge(read_instance(a.instance),Path(a.output).read_text());print(json.dumps(result,indent=2));raise SystemExit(0 if result['valid'] else 1)
