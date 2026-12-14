#!/bin/bash
# cycle.sh: poll the 2 newest submissions to final verdict, then wait until the next 2-submission window opens
S=/private/tmp/claude-501/s/186097679983/scratchpad
J=$(curl -s "https://codeforces.com/api/contest.status?contestId=2291&handle=freakycoder_151&from=1&count=2")
read A TA B TB <<<$(echo "$J" | python3 -c "import json,sys;r=json.load(sys.stdin)['result'];print(r[0]['id'],r[0]['creationTimeSeconds'],r[1]['id'],r[1]['creationTimeSeconds'])")
bash $S/poll.sh $B; bash $S/poll.sh $A
now=$(date +%s); w=$((TB+605-now)); [ $w -gt 0 ] && sleep $w; echo "window open $(date -u +%T)"
