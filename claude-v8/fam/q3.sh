cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
until [ "$(cat res/ew25_15.txt 2>/dev/null | wc -l)" -ge 16 ]; do sleep 2; done
./ab2.sh spr2 "v14a1 ROUTE_SPR=2" "v14a1" "1 2" $SPT
./ab2.sh spr2au "v14a1 ROUTE_SPR=2 ROUTE_SPAU=1,0" "v14a1" "1 2" $SPT
./ab2.sh spr2ht "v14a1 ROUTE_SPR=2 ROUTE_SPHT=.5,.7" "v14a1" "1 2" $SPT
touch tmp/q3.done
