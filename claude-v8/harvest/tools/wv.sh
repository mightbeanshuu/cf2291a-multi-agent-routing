# usage: wv.sh PREVID ; waits until newest id != PREVID and verdict not TESTING
P=$1
while true; do
 R=$(curl -s 'https://codeforces.com/api/contest.status?contestId=2291&handle=freakycoder_151&from=1&count=1' | python3 -c "import sys,json;s=json.load(sys.stdin)['result'][0];print(s['id'],s.get('verdict'),s.get('points'))" 2>/dev/null)
 set -- ${=R}
 if [ -n "$1" ] && [ "$1" != "$P" ] && [ "$2" != "TESTING" ] && [ "$2" != "None" ]; then echo $R; break; fi
 sleep 12
done
