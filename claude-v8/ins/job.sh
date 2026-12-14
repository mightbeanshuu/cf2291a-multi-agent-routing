#!/bin/bash
# job.sh VARIANT CASEPATH SEED  -> out/VARIANT/<set>_<case>-<seed>.{out,err,sc}
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
V=$1; F=$2; SEED=$3; D=claude-v8/ins/out/$V; mkdir -p $D
b=$(basename $(dirname $F))_$(basename $F .in)
case $V in
  base) BIN=claude-v8/ins/v14s4; ENVS="";;
  fb0) BIN=claude-v8/ins/v14x; ENVS="ROUTE_FB=0";;
  fb0f1) BIN=claude-v8/ins/v14x; ENVS="ROUTE_FB=0 ROUTE_FINSEC=1.2";;
  ins01) BIN=claude-v8/ins/v14x; ENVS="ROUTE_INS=01 ROUTE_INSSEC=.6";;
  ins01f1) BIN=claude-v8/ins/v14x; ENVS="ROUTE_INS=01 ROUTE_INSSEC=.6 ROUTE_FINSEC=1.2";;
  ins01l) BIN=claude-v8/ins/v14x; ENVS="ROUTE_INS=01 ROUTE_INSSEC=1.5";;
  fb0f06) BIN=claude-v8/ins/v14x; ENVS="ROUTE_FB=0 ROUTE_FINSEC=.6";;
  ins01f06) BIN=claude-v8/ins/v14x; ENVS="ROUTE_INS=01 ROUTE_INSSEC=.6 ROUTE_FINSEC=.6";;
  ins3f1) BIN=claude-v8/ins/v14x; ENVS="ROUTE_INS=3 ROUTE_INSSEC=.3 ROUTE_FINSEC=1.2";;
  rel) BIN=claude-v8/ins/rel/v14i1; ENVS="";;
  relc) BIN=claude-v8/ins/rel/v14i1c; ENVS="";;
  *) BIN=claude-v8/ins/v14x; ENVS="$VENV";;
esac
env $ENVS ROUTE_SEED=$SEED $BIN < $F > $D/$b-$SEED.out 2> $D/$b-$SEED.err
./bin/local_scorer $F $D/$b-$SEED.out | tail -1 | grep -o '[0-9.]*$' > $D/$b-$SEED.sc
