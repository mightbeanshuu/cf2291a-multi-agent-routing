#!/bin/bash
# runvar.sh BINS DIR...  -> runs calib.py on each variant dir, writes DIR/result.txt and prints it
cd "$(dirname "$0")/../../.."
B=$1; shift; X=${SECS:+--secs $SECS}
for d in "$@"; do python3 claude-v8/agents/goldmine/calib.py "$d" --bins "$B" $X > "$d/result${SECS:+-T$SECS}.txt" 2>&1; echo "=== $d"; cat "$d/result${SECS:+-T$SECS}.txt"; done
