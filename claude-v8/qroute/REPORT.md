# qroute: Lagrangian position-indexed (q-route) relaxation (saved by main session 13 Dec) — DEAD, no release
Bound gap vs champion (S-units/link, 300 its, approx cost model factor 1, not a strict bound): t10 3.64, t23 3.83, t01 0.51, t14 0.96, t05 5.77, t18 6.16, t03 1.20, t17 2.16.
Relaxation never converges (76-147 unvisited, 68-120 repeated). DP 5.2 ms at n=450; 50 warm its + arcs = 0.75 s judge clock.
(a) V(k,last) added to beam value: free-time best +0.096 (se .067); real time negative. (b) constructor: .65 vs .78 lin. obj. (c) q-route reduced costs as steering: free-time sparse +0.16..0.18 (se ~.1), real-time +0.006..0.056; precedence negative even free.
Files qroute/: LOG.md res.txt qr.h patch.py mk.sh run.py sum.py qdiag.cpp q6.cpp bin/q6 bin/qdiag.
