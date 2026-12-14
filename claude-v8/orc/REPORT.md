# orc — oracle trace + FRONTIER (fragment-merging) beam prototype (13 Dec 2026, main session)

## Oracle hunt (negative)
- m9s t01 (n=275): champion k1clk @2.55 = 48.796. 16x compute (ROUTE_CLOCK .16; NOTE ROUTE_CLOCK is a clock SPEED, larger = less compute) = 48.792 on 2 seeds.
  1/16 compute (ROUTE_CLOCK 40) = 48.417 (-0.8 %). cs anneal 150 s from scratch = 48.33 / 48.17. => nothing we own beats the champion; no oracle to trace.
- k1tr.cpp = k1clk + ROUTE_ORACLE=<order file>: prints the rank of an oracle order's prefix among the beam's proposals at each depth and force-keeps it (TR/IN/LOST lines on stderr). Ready for use if a better order ever appears.
- 13x compute on m13 t13s1 +0.42 %, clu11 t06 +0.71 % -> no family is compute-hungry.

## Frontier beam (fbm.cpp) — structurally different core
Agents are processed in Smith-rank order. State = set of path fragments over ranks 0..x, kept sorted by composite ratio O/P.
Agent x: new fragment | append to a tail | prepend to a head | join tail->x->head. Every Hamiltonian path is reachable.
Cost = internal fragment costs + composite-Smith cross cost (exact lower bound; future agents always sort after all fragments, so their part is a constant).
Score = links - cost/B + H(open ends) - bridge estimate. All states of a level share the same future set.
- Viability on champion orders (frag.py): open fragments per cut 12-19 (dense n=275), 22-37 (sparse n=450); composite bound grows ~linearly to the final regret.
- Window-free copies benchmarks/nw9 (d01 d14 d15 = m9s t01/t14/t15, s10 s23 = m11 t10/t23). Champion: d01 49.159, d14 46.730, d15 44.365, s10 37.680, s23 36.557.
- d01 results (W=2000, ~3 s): H = HT*optimistic best future link: HT .8 -> 36.0 (hoards singletons, regret .28 B); HT .3 -> 46.7.
  Per-end constant PHI (H = HT*h - PHI*100*alpha): HT 1 PHI .5 -> 47.70 (theory: an open end is worth E[realised] - v/2).
  + bridge estimate (each gap between consecutive fragments needs a future agent placed before all later fragments; FBR weight): BR 2-5 -> 48.0-48.25. W 6000 -> 48.25 (H-limited, not width-limited).
  Best raw = 48.25 = -1.9 % vs champion. Stats: S/link 91.5 vs 93.1, R .116 vs .096, regret .030 vs .0215.
- + lsx polish (LS_INIT, LX_T0 4, 3 s): 48.93 = -0.5 % vs champion (champion + same polish 49.168). Frontier result is not LS-optimal; polish +1.4 %.
- Link overlap champion vs frontier+polish: 140 of 274 (51 %). Two orders within 0.5 % share half their links -> many distinct near-equal optima; local optimality of the champion is not a global certificate.
Status: NOT better. Conditioning problem: states of a level differ in number of made links, so H level errors of ~1 S-unit per end swing the search (sharp HT/PHI ridge). Needs a far more accurate open-end value (competition/prices, learned tables) to matter.
Tools: g.sh (TEST HT PHI [VAR=VAL..]), st.py (S/link, R/link, regret, displacement), env FW FKT FKH FBAND FHT FPHI FBR FBM FPRE FLAM FKAP FPASS FDBG.
- All five nw9 tests, FHT 1 FPHI .45 FBR 4 W 2000, raw / +lsx polish 3 s / champion:
  d01 48.25 / 48.93 / 49.16 (-0.5 %); d14 45.04 / 46.48 / 46.73 (-0.5 %); d15 42.48 / 43.81 / 44.37 (-1.2 %); s10 34.69 / 36.51 / 37.68 (-3.1 %); s23 33.76 / 35.64 / 36.56 (-2.5 %).
  => behind on every test, most on sparse. Prototype ignores windows/precedence. Next step if pursued: learned open-end value table (features: best adjusted future link, age, fragment size) fitted on the beam's own traces; auction prices for competition.

## 13 Dec ~12:00 — foreign-order trace, position profile, backward tail (all on today's faithful copies)
- TRACE of a foreign near-equal order (fbm+polish 48.997 vs champion 49.184 on nw9 d01, -0.38 %) through the champion beam (k1tr): dropped at depth 7, afterwards ranked at the very bottom of all proposals (e.g. 455731 of 456832), score gap to best proposal .006-.009 objective units.
  Prefix trajectories (links made minus regret charged, champion minus foreign): +.0034 already at depth 55, then parallel (+.0032..+.0039) to the end (+.0038 final).
  => the foreign order loses everything in its first 55 positions and is equal afterwards; the beam is RIGHT to drop it. No evidence that the beam's mid-way score mis-ranks near-equal orders.
- POSITION PROFILE (champion on nw9 d01 and m11 t10): price of an inversion is flat across ranks (dense ~.1-.19 S-units per 10-rank pair, sparse ~.03), regret charged ~3 (dense) / ~4 (sparse) S-units per agent throughout.
  Link W by decile: dense 83.8 84.9 85.4 86.9 87.3 86.7 87.0 84.6 84.1 85.7 (ends -2..-3, symmetric = one-sided rank window);
  sparse 69.1 73.6 73.7 73.3 73.9 72.3 73.8 70.7 69.1 60.7 (front -4.5, last three deciles -3 / -4.5 / -13 = one-sided window + depletion).
- BACKWARD TAIL (forward champion, then re-solve the last 30 % / 50 % on the exact sub-instance forward (control) vs on the REVERSED sub-instance, each with a full extra budget): m11 t10 36.69 -> fwd 36.80 / back 36.78 (30 %), 36.75 -> 36.86 / 36.66 (50 %); t23 35.52 -> 35.55 / 35.53, 35.48 -> 35.59 / 35.57.
  => building the tail backwards is no better than re-solving it forwards (+0.1-0.3 % either way, with double compute). Depletion just moves to the junction. DEAD.
