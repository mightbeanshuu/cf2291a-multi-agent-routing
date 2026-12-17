#!/bin/bash
# wt.sh COPY BIN W : wall seconds of a pinned-width run
s=$(python3 -c "import time;print(time.time())"); HV_W=$3 ROUTE_SECONDS=1.85 ./bin/$2 < inst/$1.in > /dev/null 2>&1; e=$(python3 -c "import time;print(time.time())"); echo "$1 $2 $3 $(python3 -c "print(round($e-$s,3))")"
