# speed3 (18 Dec, agent report saved by main session) — exact speedups on hr1; target 1.2x NOT reached
Best exact: p7+p5/p8 (speed2 ports) x1.095 quiet (dense x1.100, sparse x1.075; cycles x1.097), but x0.92 under memory contention (s10a x0.74).
Own instruction cuts (m1 no zero-fill, sf chunked filter, dd compact parent hash, rr same-word fast path) = ~7 % fewer instructions, x0.995 quiet (v7), x1.087 loaded. Closed: threshold pruning (nth_element order must stay identical), ub, pf, AVX2 (untimable on ARM; ordered doubles).
Identity: 75/75 copies byte-identical at FIXW 1500 (170 hashes) for v1/v7/v9, plus garbage-fill check; FIXW 6000 identical on 8 copies.
Equal time vs hr1 (SECS 1.85, loaded Mac): p7+p5 dense +0.058 % (.008, 4/4), sparse -0.042 (.120); v7 dense +0.016..+0.037, sparse noise.
Releases (not GCC-compiled, not judge-tested): s3p5_release.cpp 64,320 B (p7+p5/p8), s3_release.cpp 64,265 B (v7, no extra memory). Notes: NOTES.txt, timing tim2.py.
