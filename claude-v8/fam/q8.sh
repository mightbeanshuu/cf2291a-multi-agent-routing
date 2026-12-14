cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
./ab2.sh io05 "dev4 ROUTE_SPGS=30 ROUTE_FBD1=16 ROUTE_FBK=1 ROUTE_SPIO=1" "v14a1" "1 2" $SPT
./ab2.sh io10 "dev4 ROUTE_SPGS=30 ROUTE_FBD1=16 ROUTE_FBK=1 ROUTE_SPIO=1 ROUTE_SPHT=1" "v14a1" "1 2" $SPT
touch tmp/q8.done
