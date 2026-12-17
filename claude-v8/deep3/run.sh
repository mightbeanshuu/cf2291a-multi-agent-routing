#!/bin/bash
# run.sh JOBFILE EVF : jobs "TAG ENV BIN INST SEED" (ENV comma-separated or -), 2 in parallel
cd "$(dirname "$0")"; export EVF=$2
sed 's/ - / _=0 /' $1 | xargs -P 2 -L 1 ./ev.sh
