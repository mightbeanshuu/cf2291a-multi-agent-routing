#!/usr/bin/env python3
# watch_subs.py: poll the public CF API for handle's 2291 submissions; print one line per submission when it reaches a final verdict.
# Keeps state in watch_seen.txt so restarts do not repeat; also appends to watch_log.txt.
import json,time,urllib.request,os,datetime,sys
H=os.path.dirname(os.path.abspath(__file__));seen_f=H+'/watch_seen.txt';log_f=H+'/watch_log.txt'
seen=set(open(seen_f).read().split()) if os.path.exists(seen_f) else set()
best=float(sys.argv[1]) if len(sys.argv)>1 else 910.989
first=not seen
while True:
    try:
        d=json.load(urllib.request.urlopen("https://codeforces.com/api/contest.status?contestId=2291&handle=freakycoder_151&from=1&count=30",timeout=30))
        for s in reversed(d.get('result',[])):
            v=s.get('verdict');sid=str(s['id'])
            if sid in seen or v in (None,'TESTING'):continue
            seen.add(sid);open(seen_f,'a').write(sid+'\n')
            p=s.get('points') or 0;t=datetime.datetime.fromtimestamp(s['creationTimeSeconds']).strftime('%H:%M')
            line=f"{sid} {t} {v} {p:.3f} {s['timeConsumedMillis']}ms {s['memoryConsumedBytes']//1048576}MB"
            if p>best: line+=f"  NEW BEST (was {best:.3f})";best=p
            open(log_f,'a').write(line+'\n')
            if not first:print(line,flush=True)
        first=False
    except Exception as e:
        pass
    time.sleep(45)
