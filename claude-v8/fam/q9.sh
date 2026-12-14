cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
./ab2.sh combo "dev3 ROUTE_SPGS=30 ROUTE_FBD1=16 ROUTE_FBK=1 ROUTE_FBD2=280 ROUTE_SPSEC=.15" "v14a1" "1 2 5 6" $SPT
./ab2.sh combo8 "dev3 ROUTE_SPGS=30 ROUTE_FBD1=8 ROUTE_FBK=1 ROUTE_FBD2=280 ROUTE_SPSEC=.15" "v14a1" "1 2 5 6" $SPT
touch tmp/q9.done
