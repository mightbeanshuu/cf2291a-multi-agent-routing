#!/bin/bash
# usage: cfg.sh INST CLOCK "cfg1" "cfg2" ...   (bash word-splitting of each cfg)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/eax
inst=$1; clk=$2; shift 2
for c in "$@"; do echo "== $c"; env $c ROUTE_CLOCK=$clk EAX_V=100000 ./eax < $inst 2>&1 >/dev/null | grep -E "seeds|final"; done
