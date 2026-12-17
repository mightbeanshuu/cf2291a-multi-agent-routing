#!/bin/bash
# idchk.sh BIN_A BIN_B [envB] : pinned-width (HV_W=2000) output identity over all inst copies
i=$1; a=$(HV_W=2000 ROUTE_SECONDS=1.85 ./bin/$2 < inst/$i.in 2>/dev/null | md5); b=$(env $4 HV_W=2000 ROUTE_SECONDS=1.85 ./bin/$3 < inst/$i.in 2>/dev/null | md5); echo "$i $([ "$a" = "$b" ] && echo SAME || echo DIFF)"
