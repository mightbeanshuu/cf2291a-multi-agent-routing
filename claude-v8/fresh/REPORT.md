# Independent from-scratch solver (agent, 14 Dec 2026): does not beat the champion
Paired at 1.85 s on 44 instances: -1.79 % (se .25), 0 wins / 42 losses / 2 ties; all valid; 34 MB peak.
- mirror9 x25 -1.39 % (se .28); faith x10 -1.41 % (se .08); lpd10 x5 -1.56 % (se .22); ms7e x4 -5.59 % (se .33).
- Closest: tight-window t07/t20 ties, t16 -.02, t24 -.14 (6 s reaches baseline), t25 -.17, t12 -.25, t13 -.30, t08 -.21, t21 -.35. Worst: sparse/skewed (t06 t10 t19 t23 ms7e) -3..-6 %, paying more ordering cost (t10 .706B vs .671B).
Design: beam over (left-behind set, ahead set, last) with exact Smith+inversion cost, damped re-linearisation, forward/backward runs, final beam restricted to union edges, segment-move polish + exact window DP K=10.
Structure notes: champion answers are local optima for segment moves <=3, block swaps, segment exchange, window DP K<=13, chain DP, ruin-recreate, ILS, SA. Champion 1 ms output already 48.12 on t01. Champion answers change ~half their edges between 0.15/0.3/1.85 s. Faith copies: ~300 planted high-S edges, of which the champion uses 32-56 (random w.r.t. cost order).
Files: final.cpp (62.6 KB, 4.5 s default), results.txt, s_final.txt, base_scores.txt, fresh.cpp, cmp.py, runf.sh.
