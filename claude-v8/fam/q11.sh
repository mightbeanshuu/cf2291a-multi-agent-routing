cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
C="ROUTE_SPGS=30 ROUTE_FBD1=8 ROUTE_FBK=1 ROUTE_FBD2=280 ROUTE_SPSEC=.15"
./ab2.sh hk8 "dev5 $C ROUTE_SPHK=8" "v14a1" "1 2 5 6" $SPT
./ab2.sh hk6 "dev5 $C ROUTE_SPHK=6" "v14a1" "1 2 5 6" $SPT
touch tmp/q11.done
