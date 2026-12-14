cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
./ab2.sh m50f8 "dev3 ROUTE_SPGS=50 ROUTE_FBD1=8 ROUTE_FBK=1" "v14a1" "1 2" $SPT
./ab2.sh m50f16 "dev3 ROUTE_SPGS=50 ROUTE_FBD1=16 ROUTE_FBK=1" "v14a1" "1 2" $SPT
./ab2.sh m40f16 "dev3 ROUTE_SPGS=40 ROUTE_FBD1=16 ROUTE_FBK=1" "v14a1" "1 2" $SPT
./ab2.sh m60f16 "dev3 ROUTE_SPGS=60 ROUTE_FBD1=16 ROUTE_FBK=1" "v14a1" "1 2" $SPT
touch tmp/q6.done
