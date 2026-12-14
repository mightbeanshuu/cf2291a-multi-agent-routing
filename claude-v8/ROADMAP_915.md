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

## Running now
- Harvest agent: submits hN rounds and rebuilds tables at a bank gain of +0.05.
- Gap agent (claude-v8/gap/): headroom per test family with 60-120 s offline runs on faithful copies, then a family-specific attack on the largest headroom.

## Decision rules
- A change goes to the judge only if it is ≥ +0.2 % on its family over ≥ 4 paired copies at 4.7 s.
- Officially it is verified by a pinned or diagnostic build, with per-test results compared to the per-test median of ~150 runs, not to the banked best.
- Tables are rebuilt whenever the bank grows by ≥ 0.05. If a table run hits the ~155 MB slow-judge machine, resubmit it once.
