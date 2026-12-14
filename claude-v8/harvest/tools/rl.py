import sys,json,time,urllib.request
u='https://codeforces.com/api/contest.status?contestId=2291&handle=freakycoder_151&from=1&count=3'
d=json.load(urllib.request.urlopen(u,timeout=20))['result']
n=time.time()
ages=[n-s['creationTimeSeconds'] for s in d]
recent=[a for a in ages if a<600]
wait=0 if len(recent)<2 else int(600-sorted(recent)[1])+3
print('top',d[0]['id'],d[0].get('verdict'),d[0].get('points'),'recent',len(recent),'wait',wait)
