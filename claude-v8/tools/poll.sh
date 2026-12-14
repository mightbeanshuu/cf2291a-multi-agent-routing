#!/bin/bash
# poll.sh ID -> waits until submission ID has a final verdict, prints verdict/points/time/mem
ID=$1
for i in $(seq 1 60); do r=$(curl -s "https://codeforces.com/api/contest.status?contestId=2291&handle=freakycoder_151&from=1&count=6"); x=$(echo "$r" | python3 -c "import sys,json;d=json.load(sys.stdin);s=[s for s in d['result'] if s['id']==$ID];s=s[0] if s else {};v=s.get('verdict','');print(v,s.get('points',''),s.get('timeConsumedMillis',''),s.get('memoryConsumedBytes',0)//1048576) if v and v!='TESTING' else print('')" 2>/dev/null); if [ -n "$x" ]; then echo "$ID $x"; exit; fi; sleep 15; done; echo "$ID timeout"
