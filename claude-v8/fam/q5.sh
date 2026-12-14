cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
./ab2.sh sec15 "dev2 ROUTE_SPSEC=.15" "v14a1" "1 2" $SPT
./ab2.sh gs50f8 "dev2 ROUTE_SPGS=50 ROUTE_FBD1=8 ROUTE_FBK=1" "v14a1" "1 2" $SPT
./ab2.sh gs50f16 "dev2 ROUTE_SPGS=50 ROUTE_FBD1=16 ROUTE_FBK=1" "v14a1" "1 2" $SPT
./ab2.sh gs50f8s "dev2 ROUTE_SPGS=50 ROUTE_FBD1=8 ROUTE_FBK=1 ROUTE_SPSEC=.15" "v14a1" "1 2" $SPT
touch tmp/q5.done
