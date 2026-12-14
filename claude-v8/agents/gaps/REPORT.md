# Code-gap agent report (11 Dec, condensed by the main session; the agent could not write files)
Outcome: no correctness bug in claude-v8/v12.cpp; no fix moves the local score beyond noise (+-0.15%). Variant with all fixes env-gated: v12g.cpp (diff: v12g.diff). Not worth a submission.
Bundle v12g vs v12 (28 instances, 2 seeds per batch): +0.03%, -0.01%, -0.01%, +0.08%, +0.10%. Only repeatable instance effect: t07b +0.4..0.6%.
Findings (line numbers in v12.cpp):
1. Beam finisher repeats identical deterministic passes once 6 (direction,horizon) combos give no gain (lines 600-737): t07 (n=70) wastes ~1.8 s, t20 (n=25) 5144 passes 0 gains; no repetition for n>=390. Fix ROUTE_STAG (widen beam, early true-weight tail). Effect noise.
2. 0.95 s NN construction is thrown away on single-anneal families (#6/#19/#10/#23). Fix ROUTE_NNFRAC=0: +0.15..0.19% on geo+sparse3, inside noise.
3. Two log() calls per trial = ~1/3 of anneal time. Fix ROUTE_FD (3rd-order series): rate +10..45%, score unchanged.
4. Guided partner lists use a one-sided window filter (lines 433-434): 25-38% of top-5 partners can never be adjacent on 71%-windowed tests. Fix ROUTE_WF: no effect.
5. Finishers (window DP, relocation descent) accept by cost weight 3 instead of 1. Fix ROUTE_TRUEFIN: no effect.
6. Half of guided swaps land on the anchor's own slot (lines 545-549). Fix ROUTE_GSW: no effect.
Phase timing (v12): anneal 0.02-1.55 s at ~10 M/s, beam finisher to 4.63 s (t01: SA 45.87 -> final 46.33; t03 32.51 -> 33.35; f12 26.91 -> 27.42), window DP to 4.715 s.
Checked and fine: all move deltas, legality checks, best tracking, RNG, small-n gates, LOCAL_CHECK build on 13 instances + 60 stress runs.
Conclusion: the 1.8% gap to the leaders is not explained by a defect in this code.
