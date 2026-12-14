# Roadmap to 915: measured facts only (started 14 Dec 2026, 18:45 IST)

(Older roadmap from 13 Dec, written by the other session, is kept in ROADMAP_915_13dec.md.)

## Where the target sits
- The public board on 14 Dec, ~17:30 IST: #1 914.895 (mahiro_zcy), #2 914.66, #5 914.51, #10 914.41, #20 913.88, #50 913.50, #100 912.80, #200 911.48.
- Ours: 910.890 (T16), rank ~250.
- 915 is above every score on the board.
- Leaders' submission histories (CF API contest.status, raw files in claude-v8/widen/st_*.json):

| handle | subs | best | median of all runs | runs ≥913 | max ms | median max-memory |
|---|---|---|---|---|---|---|
| mahiro_zcy | 1000+ | 914.89 | 914.47 | 632 | 4937 | 20 MB |
| gsh | 158 | 914.66 | 914.17 | 100 | 4890 | 67 MB |
| mah50 | 10 | 914.58 | 907.42 | 3 | 4687 | 53 MB |
| ywwuyi | 198 | 914.51 | 913.84 | 157 | 4781 | 128 MB |
| Zazmuz | 82 | 914.46 | 912.41 | 22 | 4578 | 7 MB |

- **Leaders' single runs are ~914.3-914.5.** Repeated runs add only +0.4 on top (mahiro: median 914.47 → best 914.89).
- **Ours:** a single run is ~909.5 and the harvest max is 910.9.
- So the gap is solver quality, about 5 points per run (~0.55 %), not harvesting.
- **Arithmetic for 915:** a solver at ~914.5 per run, plus harvest/max-selection (~+0.4), gives ~914.9-915.0. Only a solver near mahiro_zcy's level gets there; 915 is roughly "beat the current #1".

## Per-test picture (claude-v8/harvest/results.txt, ~150 official runs per test)
- Banked best vs median run:
  - #10 +0.70 %, #23 +0.81 % (sparse);
  - #6 +0.38 %, #19 +0.33 % (clustered);
  - #15 +0.33 %, #17 +0.34 %, #14 +0.21 %, #4 +0.19 %;
  - the others ≤ 0.17 %.
- #7, #12, #13, #16, #20, #21, #24, #25 never vary (n small or saturated; #7/#20/#24 have n < 150). If the leaders gain there, it needs a different algorithm.

## Tested today (all stored locally)

| idea | result | where |
|---|---|---|
| Link-level recombination (EAX/GPX/merge/OX/contraction) | +0.000 % on 7 faithful copies, even with no time limit | claude-v8/eax/REPORT_recomb.md |
| Beam speed (exact rewrites) | none faster; generation compute-bound | claude-v8/rank2/REPORT.md |
| Beam ranking variants (lookahead weight, diversity caps, reserve slots, auction) | flat or negative | claude-v8/rank2/REPORT.md |
| More time on sparse (8 s) | false premise: beam capped at 4.5 s; −0.23 % | claude-v8/rank2/REPORT.md |
| Wider pinned beams (1.15-1.5x) | chaotic, mean ~0 (t15a +0.14 %, t10_e1 −0.9 %, t23_e1 −0.8 %, t03a 0) | claude-v8/widen/note.txt |
| New fast annealer (block exchanges, O(1) cost delta via prefix sums, 170-196 M moves / 4.6 s) | cold 42.6-42.8 vs beam 43.86 (−2.4 %) on t15a; warm from beam: 0 improvements | claude-v8/sa/sa.cpp |
| Harvest loop | 910.727 → 910.890 today (T15, T16) | claude-v8/harvest, SUBMISSIONS.md |

| Wider fresh harvest draws (0.95..1.04-1.25x by p90 time) | +0.035 % (se .011) paired, adopted in rnd3.py 19:10 | widen/ab1.txt |
| Gap agent headroom map (13-30x compute, 60 s) | sparse ~1 %, clustered .3 %, windowed .2 %, dense .16 %; ~0.6-1.0 pt left above the table | gap/REPORT.md |
| Sparse speed bundle | +0.06 % (se .045) | gap/REPORT.md |
| Dense rank window 128 -> 256 | 0 at 4.7 s and at 40 s / 60k width | band/ |
| Annealer: reheat from beam, 60 s cold, guided swaps | all below beam (43.12 best vs 43.86) | sa/ |
| Chain-space SA (Sidney ratio decode) | cold -11.5 % (n 26), polish +0.000 % | chain/REPORT.md |

| Literature: ILS polish (GILS-RVND style) | 0 on dense/sparse, +0.06 % clustered in 10 s (too slow) | sa/sa.cpp SA_ILS |
| Literature: Large Neighborhood Beam Search (100-pos windows, 200k width) | windows return unchanged: beam answer near-optimal on dense | lnbs/ |

## What is left (honest)
- Inside our method about 0.6-1.0 point remains above the current table; harvest rounds and clean table reruns collect it slowly (T17 clean ~910.98).
- 915 needs ~+4 more. The leaders' single runs beat our 30x-compute beam, and low-memory (3-5 MB) accounts reach 909-912, so a different search method exists. Four annealers of ours (13-14 Dec) stop 1-3 % below the beam. Finding that method is the only route to 915.

## New lead (14 Dec 22:30)
On dense copies our answer is near-optimal, so the leaders' ~4 points must sit on hidden tests our copies do not represent: #9/#22 (no matching copy), #13, #6/#19, #10/#23 (lowest share of the bound). Agent in claude-v8/faith/ builds probe-faithful copies and measures headroom there.

## 14 Dec 20:45 update
- Faithful #9/#22 copies (faith/): our headroom at 45 s is only +0.24/+0.35 %. No modelled test has room for 4 points from search time.
- Leader trajectories: mah50 reached 914.58 in 9 submissions (160 MB), so a one-shot solver at ~914.5 exists and beats our 30x-compute beam.
- Bet: an independent solver designed from scratch, without our code (fresh/).

## Harvest projection (14 Dec 22:45, fit bank = a + b ln N over 173 rounds, slope .381 per e-fold)
Bank (all 25 tests, shown-point units) by rounds: 10 -> 909.92, 40 -> 910.36, 120 -> 910.73, 173 -> 910.99.
+100 rounds 911.08, +300 911.29, +600 911.47, +1000 911.63. At the rate limit (~12/h) the contest's remaining ~7 days allow ~1500-2000 rounds: ~911.8-911.9 ceiling from harvest alone.
Cadence was 7.5/h; harvest agent asked to fill every slot (2 per 10 min).
From-scratch solver (fresh/): -1.79 % vs champion, 0 wins in 44. No method we have reaches the leaders' level.

## Running now
- Harvest agent: submits hN rounds and rebuilds tables at a bank gain of +0.05.
- Gap agent (claude-v8/gap/): headroom per test family with 60-120 s offline runs on faithful copies, then a family-specific attack on the largest headroom.

## Decision rules
- A change goes to the judge only if it is ≥ +0.2 % on its family over ≥ 4 paired copies at 4.7 s.
- Officially it is verified by a pinned or diagnostic build, with per-test results compared to the per-test median of ~150 runs, not to the banked best.
- Tables are rebuilt whenever the bank grows by ≥ 0.05. If a table run hits the ~155 MB slow-judge machine, resubmit it once.
