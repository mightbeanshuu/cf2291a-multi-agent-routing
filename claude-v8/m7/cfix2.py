#!/usr/bin/env python3
"""cfix2.py IN OUT: on top of cfix.py (17 Dec 20:05): main() at -O1 via function attribute (not a whole-file pragma) .
Idle VM mingw GCC: e16 11.9 s -> 9.9 s; 10-copy score check within noise (mean -0.009/copy), same run time."""
import sys
s=open(sys.argv[1]).read()
assert s.count('int main()')==1
s=s.replace('int main()','__attribute__((optimize("O1"))) int main()')   # (dropping <unordered_set> breaks short.py's macro anchor: +580 B)
open(sys.argv[2],'w').write(s);print('ok')
