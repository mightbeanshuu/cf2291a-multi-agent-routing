#!/usr/bin/env python3
# wv.py ID : wait until submission ID is judged, print verdict + points
import requests,time,sys
I=int(sys.argv[1])
while True:
    try:
        d=requests.get('https://codeforces.com/api/user.status',params={'handle':'freakycoder_151','count':10},timeout=20).json()
        for s in d['result']:
            if s['id']==I and s.get('verdict') not in (None,'TESTING'):
                print(I,s['verdict'],s.get('points'));sys.exit(0)
    except SystemExit: raise
    except Exception: pass
    time.sleep(6)
