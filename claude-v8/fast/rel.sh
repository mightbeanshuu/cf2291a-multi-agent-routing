#!/bin/bash
# rel.sh : write k1f.cpp = k1w.cpp without instrumentation (FBFIX/FBDIAG blocks, FBP() timer marks, blank lines); print byte counts
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fast
unifdef -UFBFIX -UFBDIAG ${1:-k1w.cpp} | grep -v -e '^$' -e '^FBP([0-9])$' -e '^#define FBP(i)$' > ${2:-k1f.cpp}
echo "$(grep -v '^$' k1t_orig.cpp | wc -c | tr -d ' ') -> $(wc -c < ${2:-k1f.cpp} | tr -d ' ') bytes (orig without blank lines -> release)"
