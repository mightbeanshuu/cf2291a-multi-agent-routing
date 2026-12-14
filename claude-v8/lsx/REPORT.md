# lsx: lean local search vs beam at judge budget (saved by main session 12 Dec) — NEGATIVE, no release
Calibrated clock (limit 4.75, ROUTE_CLOCK=2.55). Paired vs v14SC beam:
dense -1.05 % (0/22), windowed -1.15 % (0/20), precedence -0.85 % (0/20), sparse -2.88 % (0/36), clustered ~0 (same LS behind gate), #13 -3.9 %, small -2.2 %.
Speed is not the gap: 6.1 M moves/s, ~195 M exact O(1) insertion evals/s on t01. Tuning flat (+-0.35 %). Hybrids lose (beam time worth far more than LS time).
MELT TEST: LS started from the beam's order at T=15 refreezes at 311.99 (= scratch 311.18); T=8 -> 315.61; T=4 keeps 316.33 but cannot travel (from greedy 307.99).
=> good orders are tiny isolated basins reachable by prefix search + lookahead, not by local moves. LS 20 s still < beam 1.85 s (t01 48.48 vs 48.79).
Anatomy: LS worse on links (t01 84.0 vs 84.8/link; t03 74.8 vs 76.9) and cost regret (.0254 vs .0227 B).
Leaders' 6-7 MB fits a compact parent-pointer beam (~1000 x n x 16 B) as well as LS; measurements make pure LS the less likely explanation.
Files claude-v8/lsx/: LOG.md, lsx.h, drv*.cpp, beamclk.cpp (ROUTE_CLOCK knob), run.py, pair.py, res.txt, res_sec185.txt.
