# sa2 — fast cold-start annealer (15 Dec 2026, saved by main session from the agent's hand-back)

VERDICT: does not beat the champion anywhere. Cold: -0.3 .. -9.5 % per test. Polish after beam: +0.002 % on one test, 0 elsewhere.

Solver fsa.cpp: 9.8 MB, 27-34 M moves/s (60 M in 1.9 s), O(1) move deltas via prefix sums of O and pin; moves = block 1-3 relocate (<= D), "make link u->v" from top-K, non-adjacent swap; exact re-check on new best; cold start greedy Smith-first + EDF fallback. ~20 knob settings on f02/mt15/f18/f25: all -2.1 .. -4.7 %; best K=16 T0 20 T1 3.

| test | family | champion (1.85) | SA 1.9 s | SA 4.7 s | champ + 0.5 s SA |
|---|---|---|---|---|---|
| f02 | dense | 43.336 | -3.35 | -2.78 | +0.002 |
| f18 | dense | 31.285 | -2.76 | -2.21 | 0 |
| f25 | dense | 31.147 | -2.43 | -1.86 | 0 |
| mt03 | dense | 35.723 | -4.02 | -3.58 | 0 |
| mt15 | dense | 44.074 | -4.25 | -3.95 | 0 |
| n_s10a | sparse | 36.186 | -8.47 | -7.47 | 0 |
| n_t10_e1 | sparse | 37.095 | -9.52 | -6.84 | 0 |
| n_c06a | clustered | 38.965 | -2.31 | -1.81 | 0 |
| n_t19 | clustered | 40.347 | -0.77 | -0.27 | 0 |
| n_t13 | #13 | 27.160 | -3.70 | -4.52 | 0 |
| n_a09_2 | #9 | 28.819 | -1.52 | -1.28 | 0 |
| n_a22_2 | #22 | 29.478 | -2.28 | -2.06 | 0 |

20 s SA: f02 -1.86 %, f25 -0.87 %. Champion orders are local optima for all SA moves (13-30 M moves at T .3-6 found nothing).
Why SA loses (f02): links as good (S/link 89.8 vs 90.0) but cost/B .714 vs .700 and ~1 % more risk; Smith displacement 25.5 vs 19.6 — agents stuck inside chains of good links.
20 MB hint: a parent-pointer beam (500 levels x W 4000 x 8 B ~ 16 MB + matrices) fits rank 1's footprint as well as SA; our 50-180 MB is per-node lookahead state. "Different beam formulation" at least as likely as "annealer".
Files: fsa.cpp, run.py, stats.py, fam.txt, champ.txt, fam_res2.txt (final), fam_res.txt (pre-fix), knob.txt, kcm.txt, long20.txt, out/. Old 12 Dec files in old12dec/.
