#!/bin/bash
# run.sh JOBFILE : each line "TAG ENVSTR BIN INST SEED"; runs 2 in parallel
cd "$(dirname "$0")"
xargs -P 2 -L 1 ./ev.sh < $1
