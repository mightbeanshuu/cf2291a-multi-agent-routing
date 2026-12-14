# lk: LK-style orientation-preserving k-opt chains + ILS (13 Dec 2026, agent of session b9223c85) — KILLED
Twin SA (70 % of 3.3 s) + LK chains (cycle via dummy, exact Cor. 9 segment-reorder cost, hard constraints) + local XMY-kick ILS.
Dev set (t01a t15a s10a s23a c06a t17a) seed 1-3: 229.66 / 228.60 / 228.85 (combo up to 229.54) vs twin 228.29, champion 235.39 -> +0.1..+0.66 % over twin, still -2.4..-2.9 % vs champion.
Link value/link unchanged (s10a 66.3-66.9 vs champion 70.3; E 84-87 vs 71.8). Depth 6 vs 9 +0.00 %; valid no-reversal closings only at odd depth (3,5), depth-3 gains dominate 6:1.
Reduced-cost (alpha-like) candidate lists -0.10 % vs raw top-K. Polishing champion orders: lp16 +0.008 %, mirror9 +0.008 % (champion orders are LK depth-5 local optima).
=> SA/LK basins are themselves LK-optimal and ~2.5 % below the beam: deep sequential reordering does not create the beam's chains. Hypothesis rejected.
Files: lk/ lk.cpp run.sh one.sh summ.py LOG.md out/
