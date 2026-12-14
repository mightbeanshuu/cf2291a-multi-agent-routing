#!/usr/bin/env python3
import requests
d=requests.get('https://codeforces.com/api/user.status',params={'handle':'freakycoder_151','count':3},timeout=20).json()
for s in d['result'][:3]:print(s['id'],s['creationTimeSeconds'],s.get('verdict'),s.get('points'))
