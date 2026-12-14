# blind: independent from-scratch solver (saved by main session 12 Dec) — does not beat champion
mirror7 (ROUTE_CLOCK 2.55): blind 912.70 / 913.12 vs champion k1clk 918.44 (-0.6 %). Family: dense -0.53 %, windowed -0.73, precedence -0.41, clustered -0.92, sparse -1.35, low-syn -0.35, small tie.
Design converged INDEPENDENTLY onto ours: Smith-relabel + exact inversion-regret cost LB, prefix beam with (set,last) merging, candidates = next 16 Smith + 12 best neighbours,
cost-aware AP duals (forward edge: skipped ranks min(before i, after j); backward: pair regret), "best still-available partner" lookahead Pin/Pout (= our H), window re-opt + SA.
Its own findings: kappa (cost weight) x2 better in the beam (cf. learn agent: cost under-weighted ~1.9x); availability lookahead fixed garbage tail on path-only t23 (35880 -> 38135, bound 38331); wide beams +0.25 %/3x width; diversity caps, reverse beam, checkpoint AP duals, iterated beam with node bonuses, SA: no gain.
Process note: it briefly read champion OUTPUT permutations for two analysis scripts (deleted); later work used scores only.
Conclusion: a strong independent design lands BELOW ours -> our architecture is what good contestants reach; leaders' extra +0.7 % is something neither found.
Files blind/: solver-blind.cpp (= b2.cpp), b1.cpp, LOG.md, run.sh, runf.sh, runx.sh.
