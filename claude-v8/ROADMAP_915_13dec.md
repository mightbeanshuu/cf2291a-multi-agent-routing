# Roadmap to 915 — 13 Dec 2026 (session b9223c85), from measurements only
Now: 909.178 shown (v14M7), rank 284. #1 914.895; 58 teams >= 913; 111 >= 912. Need +5.8 (+0.64 %).

## What each lever is worth (measured)
| Lever | Evidence | Worth (official) |
|---|---|---|
| Beam speed / memory (incl. per-state slot) | slot copy ~2 % of time; profile fbGen 33 / fbFull 15 / fbUpd 12 %; half-time probe -1.1 => ~+1 per 2x compute | +0.1..0.2 realistic, never +5.8 (needs ~50x) |
| Beam width | mirror9 one round: W150 923.68, W600 926.81, W2500 928.69 (= full 928.25) | saturated: 16x width = +0.54 % |
| Re-weighting the beam (cost charge, debt, risk, band, auction) | all null within se .1 % | 0 |
| Improving finished orders (2/3-opt, Or, LK-9, assignment nbhd, splice, corridor, annealing) | champion orders are local optima of all of them | 0 |
| Lean local search instead of beam | -2.9 % (link chaining limit) | negative |
| Judge-load timing (submit on idle judge) | same body 908.66 loaded vs 909.05 idle | +0.3..0.4 on the shown score |
| Same-code reruns (shown = max) | spread +-0.15 | +0.1..0.2 |
| Portfolio of diverse beams (GMUL linearisation point) | slot/port.txt: best-of-2 W1250 -0.04 %, best-of-4 W600 -0.08 % vs one W2500, even with 1.6-2.7x the CPU; only clustered gains (+0.15..0.48 %), and the release solves clustered with the annealer anyway | negative |

## Provable ceiling (Theorem 10)
The bound is x1.067 over the champion, with >= 4 % slack on provably solved small tests -> optimistic ceiling ~933 official. 915 is not excluded by math.

## What 915 needs
- Something equivalent to ~30x compute at equal width: a better EVALUATION of partial orders, or diversity that the max over runs can harvest.
- Leaders run in 3-7 MB. Our W=150..600 beam fits that (16-19 MB with history, ~5 MB without), so a small beam with a stronger evaluation is consistent with their memory.

## Order of work
1. (done, DEAD) Portfolio/diversity.
2. fbFull: exact incremental rebuild after auction refresh (15 % of sparse time) -> +~0.1.
3. Evaluation research: what does a 30x-wider beam choose differently at the first layers where it diverges from ours? (oracle-divergence study, lp16 s10a t01a)
4. Submit only on an idle judge; compare builds within the same load state.
