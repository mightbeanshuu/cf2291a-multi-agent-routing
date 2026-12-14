cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
C="ROUTE_SPGS=30 ROUTE_FBD1=8 ROUTE_FBK=1 ROUTE_FBD2=280 ROUTE_SPSEC=.15"
./ab2.sh au0 "dev5 $C ROUTE_SPAU=0" "v14a1" "1 2 5 6" $SPT
./ab2.sh au05 "dev5 $C ROUTE_SPAU=.5" "v14a1" "1 2 5 6" $SPT
touch tmp/q12.done
