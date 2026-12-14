#!/usr/bin/env python3
# slot.py : sleep until a 2-per-600s submit slot is free (+margin), print last ids
import requests,time,sys
M=int(sys.argv[1]) if len(sys.argv)>1 else 20
while True:
    try:
        d=requests.get('https://codeforces.com/api/user.status',params={'handle':'freakycoder_151','count':5},timeout=20).json()
        ts=[s['creationTimeSeconds'] for s in d['result'] if s.get('contestId')==2291][:2];break
    except Exception: time.sleep(5)
w=max(0,ts[1]+600+M-int(time.time())) if len(ts)>1 else 0
print('slot in',w,'s');sys.stdout.flush();time.sleep(w);print('ready')
