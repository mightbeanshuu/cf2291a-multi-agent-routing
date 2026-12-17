# approx (18 Dec, agent report saved by main session) — approximate speedups: best stack ~1.13x, gate borderline
Release r1.cpp 65,493 B (fbAG 8->32; single-pass selection 1.3xWe, fallback only <0.9We). Predictor ap1 6 seeds: +0.106 (per-seed +0.08 -0.38 +0.20 0.00 +0.63 +0.06; se .134) -> not confirmed.
Equal width: AG32 x1.14 -0.078; AG16 x1.07 +0.001; single-pass sel x1.06 -0.010; SL+AG16 x1.125 +0.026 (12/17); rank-dependent window x1.08 -0.057; lazy lookahead -4.6 % (dead; lookahead must stay exact).
Equal time: dense SL+AG32 +0.055/+0.034 vs null +0.029/+0.012; sparse noise.
Findings: survivors spread over all parents (bottom decile holds ~5 %); generation cost on faithful dense copies is per parent (placed-bit walk + row fetch, 91-93 %% masked path) -> caps/early-termination save little there. Untried exact lever: byte-table masked prefix sums of oR/pR (~230 KB).
Files: NOTES.txt, ap.py, fw.py, one.py, ab.py, rel.py, r1_unshort.cpp, r1.cpp, results.
