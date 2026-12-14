#!/bin/zsh
r=$(ROUTE_DBG=1 ROUTE_SECONDS=1.85 /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/review/champ_dbg < $1 2>&1 >/dev/null | grep -E "dead=|timeUp|EMPTY|valid" | grep -v "W=300 \|W=60 " | sed -E 's/props=[0-9]+ //; s/bo=[-0-9.]+//; s/Gest=[0-9.]+ //' | tr "\n" " ")
echo "${1:t} $r"
