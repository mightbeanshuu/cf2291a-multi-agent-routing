#!/bin/sh
# w.sh : wait until the newest submission has a verdict; print id, points, age
until curl -s "https://codeforces.com/api/contest.status?contestId=2291&handle=freakycoder_151&from=1&count=1" | python3 -c "
import json,sys,time
r=json.load(sys.stdin)['result'][:1]
ok=all(s.get('verdict') not in (None,'TESTING') for s in r)
if ok:
    for s in r:print(s['id'],s.get('verdict'),s.get('points'),int(time.time())-s['creationTimeSeconds'],'s ago')
sys.exit(0 if ok else 1)"; do sleep 20; done; date +%T
