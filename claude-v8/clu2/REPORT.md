# clu2 report (clustered LS), saved by main session 12 Dec ~10:00 UTC
Build releases/v14Ca = v14Lb annealer + 1.5x speed (transposed W, link cache, skip empty precedence loop) + weak-link macro moves (30 %: segment 5-60 cut at
tournament-weakest of 6 sampled links, heat-bath reinsertion +-120, exact O(1) cost). 64423 B, 31/31 valid, winerr 0, CPU <= 4.69 s.
Holdout (16 fresh, never tuned; k06 clu-model + h06 geo-model, half n=270), same-time pairs: +0.153 % (se .032, 37/48). vs v14a1 +0.85 % (32/32).
Time scaling of v14Lb annealer: .5x -0.16 %, 2x +0.11 %, 10x ~+0.3 %, 60x +0.75 % (1 run). Speed ~+0.1 %/doubling.
Dead: schedule variants, reversal moves, double bridge, run-carrying guided moves, early weight easing, racing/restarts, best-of-2, short beam + annealer, window-10 exact reorder (+0.009 %).
Why little is left: two runs share ~47 % links (many near-equal optima); band-80 assignment relaxation mean link 68 vs annealer 66 -> bound-study +5 % is mostly bound slack.
Lesson: cross-batch comparisons biased up to +-0.4 % by machine load; only same-time pairs count.
Files: claude-v8/clu2/ (fd.h, rel_d.h, drv.cpp, wdp.cpp, apb.cpp, mkrel.py, fresh/, res.txt).
