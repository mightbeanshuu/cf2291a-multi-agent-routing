# edge/LOG.md — why precedence edges make the beam search worse (13 Dec 2026). Appended as results arrive.
Files: k1e.cpp (= sp11/k1t.cpp copy, edited only here), mktr.py (builds the shadow tracer k1etr.cpp from a solver source), ana.py, run1.sh, walk.sh, bins/.
Baseline binary: bins/base = k1e.cpp -DFBLAM2=1.3. Wide: bins/wide = same + -DFBWMAX0=100000.

## 1. Oracle hunt (lp16 t01a dense, t17a windowed, s10a sparse); local_scorer points
Judge budget = bins/base at ROUTE_CLOCK 2.55, seeds 1-8, two at a time (machine was loaded by other jobs the whole session: load average 8-13 on 4P+4E cores, so "2.55" here is weaker than on a quiet machine: m9s t01 seed 1 gave 48.59-48.77 depending on load).
| instance | base 8 seeds mean (sd), best | wide cap 100000 at CLOCK .3 (8x), seeds 1-4 | wide at CLOCK .1 (25x), seed 1 | best order found | gain over base mean |
|---|---|---|---|---|---|
| t01a | 48.520 (.020), 48.542 | 48.584 48.563 48.543 48.570 | 48.5956 | 48.5956 | +0.16 % |
| t17a | 33.354 (.039), 33.423 | 33.537 33.505 33.518 33.493 | 33.514 | 33.5366 | +0.55 % |
| s10a | 36.166 (.156), 36.436 | 36.335 36.528 36.393 36.475 | 36.515 | 36.5276 | +1.00 % |
60 s walks (lsx, LX_T0=4) from the two best orders of each instance: +0.000 six times (returns the start). Saved: ord/t01a_best_48.5956.ord, ord/t17a_best_33.5366.ord, ord/s10a_best_36.5276.ord.
Raw: step1a.txt (base), step1b.txt, step1d.txt, ctl.txt (wide), step1c.txt (walks).

## 2. CONTROL that changed the question: the same compute on the edge-free parents (m9s t01, m9s t17, sp11 t10)
| instance | base 8 seeds mean (sd) | wide 8x, 4 seeds mean (sd) | gain (se) |
|---|---|---|---|
| m9s/t01 (no edges) | 48.670 (.047) | 48.828 (.029) | +0.32 % (.05) |
| lp16/t01a | 48.520 (.020) | 48.565 (.017) | +0.09 % (.02) |
| m9s/t17 (no edges) | 33.480 (.059) | 33.606 (.031) | +0.38 % (.08) |
| lp16/t17a | 33.354 (.039) | 33.513 (.019) | +0.48 % (.05) |
| sp11/t10 (no edges) | 36.529 (.098) | 36.759 (.037) | +0.63 % (.11) |
| lp16/s10a | 36.166 (.156) | 36.433 (.085) | +0.74 % (.19) |
Cost of the edges: at judge budget -0.31 / -0.38 / -0.99 %; at 8x compute -0.54 / -0.28 / -0.89 %. Mean -0.56 % vs -0.57 %.
Scaling curve, dense pair, stock width cap 12000 (bins/base), edge-free and edge copy run back to back (scale.txt 4 seeds, scale2.txt 8 seeds):
| compute | 0.5x (CLOCK 5.1) | 1x (2.55) | 2x (1.27) | 4x (.64) | 8.5x (.3) |
|---|---|---|---|---|---|
| m9s/t01 no edges | 48.637 | 48.751 | 48.775 | 48.799 | 48.850 |
| lp16/t01a edges | 48.467 | 48.514 | 48.525 | 48.542 | 48.566 |
| edge cost | -0.35 % | -0.49 % | -0.51 % | -0.53 % | -0.58 % |
=> The premise "compute-limited with edges, saturated without" is NOT reproduced here. The edge-free parents gain as much from 8x compute (dense: more). The edge cost does not shrink with compute.
(Inference: the earlier "saturated without edges" came from a quieter machine and/or the 12000 width cap; today the same binary gains +0.2 % per doubling around the judge budget on edge-free dense.)

## 3. Autopsy tool: shadow tracer (mktr.py -> k1etr.cpp -> bins/tr)
Any number of orders (ROUTE_ORACLE, ROUTE_ORACLE2, comma-separated files) are replayed NEXT TO the beam, never forced into it. At every depth of every beam call the tracer rebuilds the order's state (placed set, last agent, exact regret, lookahead via fbFull under the current auction prices) and scores the order's next move exactly like a proposal. Printed per depth (SH lines): gap to the cut (lowest kept score), gap to the best proposal, whether the state really is in the beam, prefix links / regret, lookahead in / out, and per class of unplaced agent (blocked = has an unplaced predecessor; blocker = has a successor, not blocked; free) the lookahead credit against the links the order later really makes. BM lines (TR_BM=10): beam-level diversity / window statistics. Tracing time is subtracted from the solver clock.
Check of the shadow score against the real beam (6 traces): parent in the beam and shadow score above the cut 8580 times -> child missing 12 times (dead-end / de-dup); below the cut 181 times -> child present 2 times.
Runs: per instance one judge-budget run (seed 1), shadows = 4-5 wide-beam orders (O) + the 8 base-seed orders (F). `claude-v8/edge/trall.sh NAME INSTFILE 1`, then `python3 ana3.py ord/NAME.M1.tr nO`.

## 4. Where the oracle is lost (main beam call; S-units, 1 S-unit = 0.0026-0.0037 % of score)
| instance | oracles | depths below the cut (of n) | first such depth | largest deficit below the cut | beam spread best-median | later lead over the beam's best proposal |
|---|---|---|---|---|---|---|
| t01a (edges, n 275) | 5 | 2-7 | 29 29 145 65 124 | 7-14 | 48 | 76-106 |
| m9s t01 (no edges) | 4 | 3-29 | 30 30 20 30 | 4-33 | 46 | 165-263 |
| t17a (edges, n 370) | 5 | 3-4 | 48 34 48 34 48 | 4-10 | 60 | 463-522 |
| m9s t17 (no edges) | 4 | 2-11 | 34 34 30 30 | 2-23 | 58 | 325-392 |
| s10a (edges, n 450) | 5 | 1-11 | 20 24 24 63 24 | 7-23 | 72 | 342-543 |
| sp11 t10 (no edges) | 4 | 1-4 | 29 22 44 29 | 2-11 | 64 | 358-537 |
Margin of the oracles above the cut by depth decile (mean over oracles): t01a 39 27 33 42 41 29 55 59 80 151; m9s t01 37 8 42 99 162 173 185 153 159 259; t17a 60 22 47 77 132 201 328 402 483 526; m9s t17 44 21 49 127 125 175 363 364 338 357; s10a 24 58 110 186 271 342 389 434 409 435; sp11 t10 30 83 153 206 264 293 253 329 461 499. Beam width We in the same deciles, t17a: 1317 1115 1050 1168 1261 1217 1345 1271 1256 2247 (lowest where the margin is thinnest; same shape on all six).
By which term, at the depths where an oracle is below the cut, oracle minus the judge-budget orders that are above the cut there (means):
| instance | cases | cut gap | prefix links | regret | lookahead in (x.5) | lookahead out (x.5) | blocked agents carried (diff) | value realised later (links - regret) |
|---|---|---|---|---|---|---|---|---|
| t01a | 27 | 5.5 | -34.2 | -3.3 | +10.6 | -2.2 | -0.26 | +78 |
| m9s t01 | 38 | 11.3 | +31.1 | +58.3 | -9.3 | +7.7 | 0 | +186 |
| t17a | 17 | 2.4 | -28.9 | +15.6 | +3.9 | +13.2 | -0.24 | +457 |
| m9s t17 | 27 | 7.7 | -27.4 | +12.9 | +10.6 | +6.0 | 0 | +368 |
| s10a | 30 | 6.1 | -69.4 | +0.1 | +33.1 | +10.9 | +0.70 | +519 |
| sp11 t10 | 10 | 4.9 | -68.0 | -15.6 | +4.6 | +29.6 | 0 | +394 |
Oracle group minus judge-budget group at 5-15 % depth: prefix -54..+16, lookahead -33..+35, value realised later +31..+47 (t01a), +383..+414 (t17a), +409..+478 (s10a); edge-free +172..+195, +290..+339, +295..+386.
=> Same picture with and without edges: the better order is a few S-units short on the prefix in the first 5-20 % of the order, inside a spread of 46-72, falls out at 1-11 depths, and from then on would lead the beam by hundreds of S-units. The lookahead sees none of the later value. It is a thin-margin early lottery, not a wrong term.

## 5. The three edge questions
(a) Lookahead lists vs precedence. Statically impossible links in the top-12 lists (x must precede y by the closure, or a third agent is forced between), recomputed independently of the solver's adjacency table: 0 in every call of every instance. Dynamically nothing more can become impossible by precedence alone (an unplaced ancestor of x other than y would have to be a descendant of y = the static case). What remains is optimism about blocked agents:
 - blocked unplaced agents, mean over depths: 25.6 of 138 (t01a), 34.5 of 185 (t17a), 37.3 of 225 (s10a); agents whose best in-link comes from a blocked agent 25.8 / 33.6 / 38.7; best out-link goes to a blocked agent 24.7 / 31.4 / 43.6. Oracle and judge-budget orders differ by under 1 agent in each of these counts.
 - lookahead over-credit per agent (credit minus links later made, x.5), first three quarters of the order: t01a blocked 2.3-3.2 vs free 2.5-3.5 (O), 1.9-3.6 vs 3.1-3.9 (F); t17a blocked 8.6-11.6 vs free 7.0-7.4 (O), 10.6-12.9 vs 8.0-8.8 (F); s10a blocked 11.0-13.4 vs free 9.1-9.7 (O), 11.8-12.5 vs 10.3-11.0 (F). So blocked agents are over-credited by 1.5-4 S-units more on windowed/sparse, not on dense.
 - share of the lookahead's mis-ranking (over-credit of F minus over-credit of O) carried by blocked agents, by quarter of the order, against their share of the unplaced agents: t01a 39 / 20 / -49 % (population 21 / 20 / 13 %; totals only 55 / 40 / 27 S-units); t17a 39 / 31 / 19 % (20 / 19 / 17 %; totals 339 / 311 / 192); s10a 17 / -6 / -17 % (20 / 16 / 13 %; totals 349 / 270 / 146). Excess over the population share: about 100 of 840 S-units on t17a, none on s10a, noise on t01a.
 - edge-free parents show the same total mis-ranking with no blocked agents at all (142 / 78 / 48, 264 / 256 / 149, 234 / 162 / 121).
(b) Window held back by blocked agents. Lowest unplaced agent is blocked: 0.0-0.5 % of depths on the 39 shadow paths, 0.0-0.23 % of beam states. Lag of the window start behind the depth (k - minRank, beam mean): 40.4 vs 33.6 (t01a vs parent), 60.7 vs 54.8, 92.0 vs 96.8. Blocked agents inside the candidate window: 17.3 of 98 (dense), 16.2 of 106 (windowed), 23.2 of 156 (sparse). Largest jump of any oracle over unplaced lower-rank agents: 95 of 128, 126 of 128, 182 of 200 with edges; 89, 125, 197 without. No oracle move was outside the window.
(c) States that differ only in blocked agents. Taken literally this cannot happen: if x is unplaced-and-blocked in one state and placed in the other, its unplaced predecessor is in the difference too, back to a free agent. Looser version measured on the beam (150 sampled states per 10th depth, nearest neighbour by placed set): distance 1.97 vs 2.14 agents (t01a vs parent), 2.11 vs 2.10, 2.53 vs 2.58; share of the differing agents that sit on any edge 0.36 / 0.32 / 0.33 against 0.40 / 0.39 / 0.39 of all agents; neighbour pairs differing only in edge agents 12.7 / 10.1 / 7.5 % against 15.7 / 14.9 / 15.1 % by chance; distinct last agents 64 vs 71, 67 vs 72, 109 vs 113. Edge agents are slightly under-represented in what distinguishes neighbouring states.
Side observation: beam width at equal clock is 6-9 % lower with edges (1736 vs 1846, 1206 vs 1325, 1067 vs 1176 states; single runs under load). FINDINGS.md already lists the "precedence ready mask" speed-up as -0.002 %.

## 6. Verdict: KILL CRITERION MET, no solver change made
No edge-specific mechanism. The oracle is lost for the same reason with and without edges, the edge-free parents are at least as compute-hungry, and the edge cost is the same at 0.5x and 8.5x compute. k1e.cpp is my unedited 14:42 copy of sp11/k1t.cpp (0 bytes added; the original was changed by someone else at 14:54, one line, inert at the default R0MODE=0). Step 3 not run; lp9 not touched.
The decile profile (margin thinnest where the width is lowest) points at front-loading the width, which is not edge-specific and was already tested: FINDINGS.md / fspec/REPORT.md, exp(-b k/n) profile, +0.015 % (se .082) and -0.166 % (se .056). Not re-run.
Inference, not measured: the edge cost (-0.3 to -1.0 %) is mostly a real loss of achievable value (edges forbid 20-36 of the pair inversions the edge-free order uses), since neither 8x beam compute nor 60 s walks recover any of it.
Not verified: (1) only wide-beam oracles were available; they share the beam's scoring, so a scoring flaw common to narrow and wide beams would not show. Walks found nothing above them. (2) One beam seed per instance for the traces, 3 instance pairs, a/b variants and clustered not traced. (3) All timings under heavy machine load. (4) Only round 2 (dense/windowed) and the single sparse round were analysed in detail.
Kept: ord/*.w* (wide orders), ord/*.b.* (base orders), three *_best_*.ord. Trace files deleted (regenerate with trall.sh).
