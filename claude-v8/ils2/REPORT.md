# ILS (clean-room, GILS-RVND style) vs champion beam — 14 Dec 2026 (agent report, saved by main session)
Verdict: cold ILS -1.0 % vs beam on n 275-450 (lpd10 mean ratio 0.9898), equal on n <= 150; warm-started from the beam +0.005 % only.
Time scaling (4-test subset): 2.3 s .9862, 4.6 s .9895, 9.2 s .9925 (~+0.3 % per doubling; ~10-16x time to match the beam). Seed noise +-0.1 %.
| test | beam | ILS cold | ratio | ILS warm | ratio |
|---|---|---|---|---|---|
| lpd10 t01a | 48.5424 | 48.4141 | .99736 | 48.5424 | 1 |
| lpd10 t01b | 48.4740 | 48.1775 | .99388 | 48.4740 | 1 |
| lpd10 t03a | 35.5667 | 35.1474 | .98821 | 35.5734 | 1.00019 |
| lpd10 t03b | 35.5566 | 35.1081 | .98739 | 35.5566 | 1 |
| lpd10 t14a | 46.1880 | 45.8321 | .99229 | 46.1880 | 1 |
| lpd10 t14b | 46.1926 | 45.8074 | .99166 | 46.2012 | 1.00019 |
| lpd10 t15a | 43.8778 | 43.1648 | .98375 | 43.8857 | 1.00018 |
| lpd10 t15b | 43.9164 | 43.2419 | .98464 | 43.9164 | 1 |
| lpd10 t17a | 33.5015 | 33.1300 | .98891 | 33.5061 | 1.00014 |
| lpd10 t17b | 33.4042 | 33.0524 | .98947 | 33.4042 | 1 |
| mirror9 t16 | 36.5955 | 36.5833 | .99967 | 36.5955 | 1 |
| mirror9 t07 | 33.1076 | 33.1076 | 1 | 33.1076 | 1 |
| mirror9 t24 | 48.7635 | 48.7625 | .99998 | 48.7635 | 1 |
Method: F = ln(Q+G) - C/B - .002E; moves on linearised W refreshed at 0.2 % G drift; O(1) cost deltas from prefix sums; windows by running slack min; precedence via moved agents' edges.
Moves: or-opt 1-3 both ways, segment exchange 1-3x1-3, target insertion, or-3opt block swap from top-8 candidate lists. Best-improvement descent with don't-look bits; perturbation 2-4 random feasible moves; SA acceptance over local optima T 3e-3 -> 1e-6, restart from best after 4000 non-improving iterations; greedy start.
Tried: longer segments (5/8) 0; or-3opt +0.1 %; reach scan 120/band 150 -> .990 (default); K/band/T/restart/perturbation tuning .987-.991 (noise); start order 0; Balas-Simonetti DP k 6-10: zero improvements on ILS optima; beam LNS of 20-40-position windows: worse.
Conclusions: the gap is global, not local (beam output is a local optimum for all these neighbourhoods). Solutions stray far from Smith order (mean |pos - rank| 17-27, max 100-160; regret only 1.4-2.5 % of B): mostly a dense ATSP on W with a weak ordering penalty. A small-memory solver at leader level likely needs population + ATSP crossover (EAX / GPX on W) or Lin-Kernighan / ejection chains relinking across 100+ positions.
Files: ils.cpp (37 KB; `ils [TL] [seed] [initOrderFile]`, ILS_* env knobs), run.sh, base/, out/final_*, ana.py.
