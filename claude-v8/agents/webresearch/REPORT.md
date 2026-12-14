# Web research: how >900 is reached on CF 2291 A (webresearch agent, 11 Dec 2026)

Status: COMPLETE. Sections: (a) this contest, (b) earlier Huawei/ICPC challenges and SA practice, (c) literature, (d) techniques T1-T6 with implementation notes, (e) ranked top 5, (f) what was searched.
No code was run or submitted by this agent; all gain figures in (d)/(e) are estimates, not measurements.

## (a) Public material about THIS contest / problem

**Plain statement: as of 11 Dec ~01:00 IST nobody has published how they reach 900+.** No editorial, no blog post, no comment
describing a method. Searched: Codeforces (announcement + all 59 comments via API, recent-actions feed, search-engine queries on codeforces.com), GitHub repo
search (EN), exa/firecrawl web search in EN/RU/ZH (Zhihu/CSDN/Luogu/cnblogs/Habr/Telegram mirrors: zero hits for this problem).
What does exist:

| # | Source | What it is | Useful? |
|---|---|---|---|
| a1 | https://codeforces.com/blog/entry/159049 (+ comments, read in full via API) | Announcement. Organisers: randomised algorithms allowed, no determinism requirement; generator will NOT be published; "each preliminary test has four final siblings with the same agent count and generator family but fresh, disjoint seeds; the final set preserves the preliminary scenario weights and size distribution". AI tools explicitly allowed. One participant mentions a "paid AI" solution at 891.914; no method. | Rules only. The "same agent count" sentence matters, see T3 below. |
| a2 | https://ideone.com/BlTiGB | Already known (= claude-v8/external/pasted.cpp). SA, 9 move types incl. guided inserts, adaptive move weights, T0/T1 calibrated from mean deterioration of rejected moves at T=0 (alpha .5 / beta .02), `dF < -25T` early reject, cost weight 1. | Already benchmarked by us (873.9 mirror2). |
| a3 | https://github.com/Kshitij-Prakash10/ICPC-Online-Challenge-2-2026- | Public repo of another (AI-assisted) participant: research notes, three solvers (budget-feasibility front end with pair bound + beam + exact subset-DP repair; SA; deterministic local search), own generators. No official score is stated anywhere in it. Findings in SOLVER_COMPARISON.md: on ultra-tight budgets the only differentiator is feasibility; SA beats perturb-and-descend by +0.41 pt/test; "planted order still beats local search on gain/risk-driven instances with tight windows -> suggests arc-based moves, Or-opt, path-patching constructions". | Same level as ours or below; no 900+ evidence. Confirms nothing new. |
| a4 | https://github.com/TheBluemist1404/multi-agent-collaboration-routing | Statement copy only. | No. |

### a5. What the public standings/status data itself says (Codeforces API, 11 Dec 00:44 IST; raw data in ../leaderboard/data)
Not a write-up, but it is the only hard public evidence about the >900 solutions, so it is recorded here.
- 3035 ranked; max 913.555; **34 people >= 910, 153 >= 905, 395 >= 900**. The top is a compressed plateau (rank 1 to rank 150 = 8.5 points = 0.9%).
  A plateau that flat, reached independently by hundreds, means ~910-913 is close to what a well-built standard search converges to on
  every test; it is not one secret trick.
- Every one of the 153 solutions >= 905 uses the whole time limit: run time deciles 4.49 / 4.57 / 4.64 / 4.67 / **4.70 (median)** / 4.72 / 4.76 / 4.81 / 4.84 s.
  Nobody >= 905 runs under 3 s -> no fast exact/constructive method; all are anytime metaheuristics. (We stop at ~4.45 s CPU; the median leader uses 4.70 s, 10% use >= 4.84 s.)
- Memory of the best submissions: rank 1 = 6.9 MB, rank 3 = 4.1 MB, rank 12 = 7.7 MB, rank 23 = 7.9 MB, rank 28 = 4.1 MB, rank 31 = 5.0 MB, rank 39 = 3.6 MB.
  4 MB is about two n x n double matrices at the official sizes (n <= ~475), or less. **So 913 is reachable with a single-solution local search (SA-like) holding nothing but S, R and a few arrays: no beam, no DP tables, no population.**
  Median memory among >= 905 is ~20 MB and 20 of them use 60-185 MB (beams / populations / DP), so both designs reach the plateau.
- Several accounts were >= 900 on their FIRST scored submission (906.2, 901.0, 900.7) and many crossed 900 within 3.5-5.5 h of the start.
  => 900-906 is what a clean first-version SA on the true objective gives; it does not need per-test tuning or probing.
  Implication for us: at 891.9 after heavy tuning we most likely carry a systematic defect (objective, move set, acceptance or time use) rather than lacking a refinement.

### a6. What the two public solvers for THIS problem have in common (and we do not)
Neither a2 (ideone) nor a3 (repo `solver-anneal/main.cpp`) is known to reach 900 (a2 is below us on mirror2; a3 states no official score), but they agree on a design that differs from ours in one respect:
- **One geometric anneal over the whole time limit** (a2: 4.20 s wall, `restarts = 1`; a3: 4.4 s), T0 calibrated from sampled worsening moves
  (a2: 0.5 x mean deterioration of rejected moves at a local optimum; a3: median|delta| / ln 2), **T1/T0 = 0.02 (a2) / 0.01 (a3)**, then a short descent.
  a3 measured T1/T0 = 0.1 as clearly worse, 0.001 ~ equal to 0.01.
- Short-biased move distance (a2: 65% <= 6, 25% <= 30, 10% anywhere), arc-guided inserts (a2 27% of moves, a3 top-10 successors), intact block moves of length 2-4,
  operator weights adapted online from improve/accept counts (a2, every 16k iterations, floor 4%).
- Ours (releases/v10h/submission.cpp lines 381-390): epochs of **0.8 s** that restart from the best with `temp = 0.5/n * 1e-4^f`, i.e. T1/T0 = 1e-4, and the SA
  stops at `limit - FINSEC` (FINSEC 3.2 s, cap 0.8*limit), so SA gets roughly 0.5-1.2 s and the beam gets ~3.2 s. See T1 below for why this matters.

## (b) Post-mortems from earlier Huawei / ICPC challenges

Read via the Codeforces API (all comments): blogs 155646 (2026 Challenge 1, contest 2251), 156400 (notes on 2251), 148541 (2025 Winter), 120925 (2023), 112838 / 115695
(2023 Spring), 107590 / 109841 (WF Challenge 2022), 105097 / 107690 (2022 Online), 94906 (2021 routing), 90185 (2021 marathon).
All of these were different problems (schedulers, cache eviction, VM placement, flow routing); their algorithmic content does not transfer. What does transfer:

| # | Source | What it says | Applies here? | Implementation note |
|---|---|---|---|---|
| b1 | icecuber, 1st place 2022, https://codeforces.com/blog/entry/105097?#comment-958999 | Went 774k -> 944k by detecting the test case in the first queries and replaying, per test, the seed that scored best in 200 earlier submissions. | Partly. It explains how a preliminary leaderboard gets inflated. Here the final set is 100 fresh instances, so seeds do NOT transfer. With our measured per-test noise (sd 0.24), best-of-10 seeds per test would be worth ~+9 preliminary points and 0 final points. | Do not chase the last 3-5 preliminary points of the 908-913 group; part of that spread is selection noise. |
| b2 | Psyho, WF Challenge 2022, https://codeforces.com/blog/entry/107590?#comment-977233 and #comment-977424 | "The best solving method highly depends on the input"; last 10 points came from choosing the best parameter set per test case; with fixed tests everyone overfits. Also describes time/memory/score side channels (we already use these). | Yes, in the transferable form: parameters per generator family. The statement guarantees every final test is a sibling of a preliminary test with **the same agent count and generator family**. | T5 below: a parameter table keyed on exact N (plus our family features as tie-break). |
| b3 | maxplus, https://codeforces.com/blog/entry/159049?#comment-1409745 ; Zinc-acetate #comment-1409170 | In Challenge 1 private and public leaderboards "had little correlation"; people dropped out of the top 100 after system tests. | Yes (same organiser, same "last positive submission" rule). | Final pick should be the build with the best mean over repeated official runs / widest family coverage, not the single best run. |
| b4 | egor_bb, 2021, https://codeforces.com/blog/entry/94906?#comment-850693 | "+20 points by adding a bunch of pragmas"; most clever ideas did nothing, the straightforward version tuned well was the result. | Weak. | Check `#pragma GCC optimize("O3,unroll-loops")` + `target("avx2")` on the SA loop only if profiling shows the loop is the bottleneck. |

No winner of an earlier Huawei round published a general SA recipe in those threads. The SA engineering sources that the top heuristic
contestants themselves point to are these (some of the current top-60, e.g. NVAL and physics0523, also appear in the earlier Huawei threads):

| # | Source | What it says | Relevance |
|---|---|---|---|
| b5 | Borys Minaiev, "Converging on Simulated Annealing", https://bminaiev.github.io/simulated-annealing | On a TSP: with a too-high T_start and too-low T_end "the algorithm spends the first 40% of the time randomly changing the solution and the last 40% doing nothing"; only the middle band is useful, so a mis-ranged schedule is equivalent to a 5x smaller time limit. Start temperature should be just high enough, not higher. Diagnose with the moving acceptance-rate curve (should fall smoothly, no flat part at the start or end). Always print transitions/second. For large instances one long run beats many short ones; check per problem. | High. See T1. |
| b6 | Psyho's tips (collected), https://adamstelmaszczyk.github.io/2023/09/06/psyhos-tips-for-programming-contests.html | #13 standard geometric schedule on elapsed time; #14 a good schedule has a slowly decreasing acceptance rate, "if it is stuck on the same value for a long time it won't be effective"; #15 kicks / soft restarts / multiple runs are "rarely" right; #17 make sure RNG, exp and the timer are not the bottleneck; #19 tracking the best lets you keep a much higher final temperature; #20 when mixing simple and complex transitions use a separate acceptance per transition; #29 test with an extended time limit before optimising. | High. See T1, T2. |
| b7 | shindannin, "焼きなまし法のコツ Ver. 1.3", https://shindannin.hatenadiary.com/entry/2021/03/06/115415 | Profile first; run 10x longer to see whether more iterations help; compute the delta without mutating the state; abort the delta computation as soon as rejection is certain; measure per-neighbourhood success statistics and re-weight; add compound neighbourhoods when one move type is often followed by another. | High for T2/T4. |
| b8 | hakomo, "詳解 焼きなまし法" (what Topcoder Marathon top-3 actually do), https://github.com/hakomo/Simulated-Annealing-Techniques : pages 近傍を大きくする, 少なくとも部分的に改善する近傍, 部分状態の未収束を収束させる, 状態を2分して同時に最適化する | (i) When elements are strongly tied, move the tied group together ("move the whole path, not one edge"); (ii) do not actively pick moves that destroy locally optimal parts, restrict to moves that improve at least one component; (iii) a well-tuned schedule spends almost all time reaching better basins, so finish the unconverged sub-states afterwards with a deterministic DP/greedy or short low-temperature SA on sub-states (this is the role our beam plays); (iv) split the state: anneal one part, compute the other part optimally. | High. (i)+(ii) -> T3, (iii) -> keep a SHORT finisher, (iv) -> T3 variant. |

## (c) Literature matching the structure

Structure recap used below. Search objective f = log(Q+G) - lambda*C/B - 0.002*E.
Unit conversion: **1 S-point = 1/(Q+G)** in f; one unit of R = 0.002*(Q+G) S-points (about 0.24*n, i.e. ~120 S-points at n = 500, so R spans more than S on large tests);
1% of B in cost = 0.01*(Q+G) S-points (about 1.2 S-points per edge). C = const + sum over ordered pairs (a before b) of o_a*p_b: a rank-1 linear-ordering cost, so
any reordering inside a contiguous range has a cost delta that depends only on that range, and two adjacent blocks A,B are in the cheaper order iff O(A)/P(A) <= O(B)/P(B).

| # | Source | What it says | Confidence it applies | Implementation note |
|---|---|---|---|---|
| c1 | Silva, Subramanian, Vidal, Ochi 2012, "A simple and effective metaheuristic for the Minimum Latency Problem" (GILS-RVND), https://www.researchgate.net/publication/229429604 | Cumulative (latency) objectives can be evaluated in O(1) per move by concatenating per-subsequence data; neighbourhoods used: swap, reinsertion, **Or-opt2, Or-opt3**, 2-opt, tried in random order; perturbation = double-bridge (exchange of two non-adjacent segments). State of the art on TSPLIB-size latency instances with only these moves. | High for the cost term (ours is a weighted latency). | We have reinsertion, swap and adjacent-block exchange in SA. Missing in SA: intact segment (2-4) reinsertion at a *guided* far position, and non-adjacent segment exchange (only in the beam). Deltas are O(1) from prefixO/prefixP: moving block X (sums oX,pX) right across M: dC = pX*O(M) - oX*P(M). |
| c2 | Schiavinotto & Stuetzle 2004, "The Linear Ordering Problem: instances, search space analysis and algorithms", https://www.researchgate.net/publication/220121257 | For linear ordering the insert neighbourhood, scanned for one element over all destinations in O(n) total (each step is an adjacent transposition), clearly beats swap-type neighbourhoods; ILS / memetic on top of it are the best performers. | Medium-high (our cost term is an LOP with matrix o_a*p_b). | "Best-insertion scan": for agent x, walk the destination j left and right; cost delta updates by +-(p_x*o_u - o_x*p_u) per step, the three edge terms are O(1) -> exact best legal destination in O(range). Use it (i) as the recreate step of a ruin-and-recreate move, (ii) as a final deterministic sweep replacing part of the beam. |
| c3 | Gambardella & Dorigo 2000, HAS-SOP / SOP-3-exchange, https://citeseerx.ist.psu.edu/viewdoc/download?doi=10.1.1.34.8082&rep=rep1&type=pdf | Path-preserving 3-exchange (= our "directed 3-edge exchange") searched lexicographically so precedence feasibility of each candidate is O(1) through a labelling pass; "don't look bits" and a "don't push stack" restrict the search to nodes whose surroundings changed. This local search is what made HAS-SOP the reference SOP method. | Medium (17/25 official tests have m = 0, so the labelling is rarely needed; the don't-look-bit sweep is the useful part). | A deterministic first-improvement sweep of path-preserving 3-exchange with segment lengths <= L (L ~ 30) and don't-look bits costs O(n*L^2) O(1)-evaluations per pass = 0.45M for n = 500: thousands of passes per second. Cheap candidate to replace seconds of beam as the finisher. |
| c4 | Ohlmann & Thomas 2007, "A compressed-annealing heuristic for the TSP with time windows", https://pubsonline.informs.org/doi/10.1287/ijoc.1050.0145 | Anneal with a penalty multiplier ("pressure") that grows during the run; variable penalty beats any static penalty on TSPTW. | Medium-low. Our hard constraints rarely bind at the solution (FINDINGS: boundary fraction ~0 except #7/#20) and "homotopy lambda" / soft budget were flat. | Only worth revisiting for the 7 tight-budget tests after T1: budget overflow penalty MU rising from ~0 to its final value over the first 70% of a single long anneal (Psyho #16 gives the same recipe). |
| c5 | Lopez-Ibanez & Blum 2010, "Beam-ACO for the TSP with time windows", https://www.sciencedirect.com/science/article/abs/pii/S0305054809003116 , code https://github.com/MLopez-Ibanez/beam-aco-tsptw | Constructive probabilistic beam search whose partial solutions are ranked by stochastic sampling (random completions) instead of a static bound, guided by learned pheromone; best published heuristic on several TSPTW sets. | Low-medium. We already have a Smith-band beam constructor that did not pay (CB_ON 0 in v10h). | Not recommended before T1-T3. If the band beam is ever revived: rank states by the best of a few greedy completions rather than the linearised partial objective. |
| c6 | da Silva & Urrutia 2010, "A General VNS heuristic for the TSP with time windows", Discrete Optimization 7:203-211, doi:10.1016/j.disopt.2010.04.002 (cited from memory, page not re-fetched) | 1-shift (single insertion) split into backward/forward sub-neighbourhoods plus 2-opt, with O(1) window feasibility from precomputed slack arrays, inside VNS with random perturbation. | Low (confirms insertion as the workhorse; windows are not our bottleneck). | Nothing new beyond our fastLegal TL/TR arrays. |
| c7 | Johnson, Gutin, McGeoch, Yeo, Zhang, Zverovitch 2002, "Experimental analysis of heuristics for the ATSP", https://www.researchgate.net/publication/2404400 | On random-matrix asymmetric instances the assignment bound is nearly tight and assignment-based patching (Karp-Steele / Zhang) is both fastest and best; on structured instances local search (iterated 3-opt, Kanellakis-Papadimitriou) wins. | Medium as a diagnostic for the uniform-S families, low as a solver (cost term and windows break pure patching). | Solve the assignment problem on w = S - kappa*R (kappa = 0.002*(Q+G)), restricted to pairs whose Smith ranks differ by <= D. Its value is an upper bound on the edge part inside the band; if our G - kappa*E is within ~1% of it, the remaining gap on that test is cost, otherwise edges. Tells T1/T3 where to look. |
| c8 | Smith 1956; Sidney 1975 (composite jobs / chains), survey https://web.mit.edu/schulz/www/epapers/lqss.pdf (already cited by research-opt) | A block kept contiguous behaves as one job with ratio O(block)/P(block); ordering blocks by that ratio is cost-optimal. | High (exact for our cost). | Basis of T3. |

## (d) Concrete techniques (what to change in the SA + beam solver)

Line numbers refer to releases/v10h/submission.cpp.

### T1. Replace the 0.8 s hot-restart epochs + 3.2 s beam by ONE anneal over ~4.2 s with a calibrated, narrow temperature band
Sources: a5 (rank 1/3 at 4-7 MB, first-submission 900+), a6 (both public solvers), b5, b6 #14/#15/#19, b8(iii); our own FINDINGS Experiment 2 and the path-family result.
- What the current schedule does, in S-points: `temp = 0.5/n * 1e-4^f` (line 388) means T0 = 0.5*(Q+G)/n ~ **60 S-points** on the uniform families (Q/n ~ 50, G/n ~ 70),
  falling to 0.006 S-points, every 0.8 s, restarting from the best (line 387). A random insertion out of a converged order loses roughly 3 good edges (~250 S-points
  including risk), so at T0 it is accepted ~2% of the time; at >10 M trials/s the "best" start is fully scrambled within the first ~0.1 s of each epoch.
  The useful band (acceptance of worsening moves falling from ~15% to ~0.5%, roughly 15 -> 0.5 S-points) is ~35% of the log range, i.e. **~0.25-0.3 s per epoch**,
  and on non-path families the SA loop exits at t = limit - min(FINSEC, FINCAP*limit) = 4.45 - 3.2 = **1.25 s after program start, constructions included** (line 386),
  i.e. at most about one epoch. So the basin our final answer sits in is produced by a ~0.3 s effective anneal; the beam then polishes it for 3.2 s.
  (The 60 S-point figure uses mirror2's Q/n ~ 50; the 2% acceptance and "scrambled in 0.1 s" are estimates from that, not measurements.)
  This is exactly b5's "first 40% random, last 40% frozen" picture, plus restarts that b6 #15 calls rarely useful.
- Why it explains the history: "SA temp x0.3..x16 flat" (the band is crossed at the same speed whatever T0 is), "more SA time is worse than beam time" (v9s06/v9s15: more
  0.8 s epochs = more independent restarts, not a longer anneal), "60 s single anneal +0.1..1.0%", "fsa 30 s +1.0-1.5%", and path-family single epoch = official gain.
  The long single schedule (fsa) was never run on official non-path tests: its gate (m <= n/2 and windowed <= n/4) never fired there.
- Change: one epoch from the end of construction to `limit - 0.3 s`; T0 = a0*Tref, T1 = a1*Tref with Tref = mean |delta| of sampled legal worsening moves at the
  start state (a2 uses a0 = 0.5, a1 = 0.01; a3 uses median/ln2 and T1/T0 = 0.01). In our parametrisation that is roughly startTemp 0.5 -> 0.1-0.25 and ratio 1e-4 -> 1/50..1/100.
  Calibrate with b5's instrument: log (accepted worsening)/(proposed worsening) per 2% of time; it must fall smoothly from ~15-20% to ~0.3-1% with no flat head or tail.
  Keep `remember()` best tracking (b6 #19: that is what allows the high final temperature). Start state = best construction, not random.
- Finisher: keep the beam/descent to <= 0.3-0.5 s (b8(iii): deterministic clean-up of unconverged sub-states is cheap; it should not own 70% of the budget).
- Re-sweep lambda (cost weight) under the new schedule: {1, 1.5, 2, 3}. The lambda = 3 gain was measured with the short anneal, where cheap cost inversions get frozen in
  (research-opt's explanation); with a long anneal the optimum may move back toward 1-2.
- Also: all 153 solutions >= 905 run 4.49-4.84 s (median 4.70). Our limit is 4.45 s CPU and the judge now reports 4.39-4.45 s, so `limit = 4.65` is +4.5% time.
  A TLE scores 0 on that test, so move in one step and check the judge-reported maximum before going further.
- Confidence: medium-high that the direction is right (three independent lines of evidence); the size is unknown until one official A/B. Estimate +0.5 to +2%.
- Cheapest test: build = v10h with epochLength = whole SA window for every family, FINSEC 0.4, startTemp 0.15, ratio 1/60, lambda 3; second build same with lambda 1.5.
  Two submissions, compare per test against v10b/v10h. If uniform tests (#1-#5, #9, #11-#15, #17, #22, #25 class) rise >= 0.5% each, continue down this path.

### T2. SA throughput (multiplies T1)
Sources: b6 #17, b7 (profile; delta without mutation; early abort), b5 (print transitions/s).
- Line 197/404/449: every trial evaluates `obj()` twice, each with a `log`. Replace by delta form: `d = log1p(dG/(Q+G)) - LAMC*dC/B - 0.002*dE`, and only compute the log1p
  when the linear upper bound `dG/(Q+G) - LAMC*dC/B - 0.002*dE` (log is concave, so linear >= exact) already passes the acceptance threshold.
- Draw the threshold first: `thr = temp * log(u)` (u from a 64k table of logs), accept iff d >= thr. No `exp` in the loop.
- Line 201 `remember()` calls `score()` (two `exp`) on every accepted move: compare `f` values (true-lambda objective kept incrementally) instead; compute the real score only on a new best.
- Legality after Metropolis ("lazy feasibility"): the O(len) window/precedence loops at lines 397-400 and 433-446 run before the delta. Compute the O(1) delta first, reject
  ~95% of proposals, then check legality only for would-be-accepted moves.
- Accepted insert = `rotate` + `refresh(lo,hi)` over the moved range (line 353). With short-biased distances (T4) this is cheap; do not add data structures.
- Print trials/s and accepted/s per move type to stderr; expected >= 30-40 M trials/s for n = 500 with flat float matrices (2 MB, L2-resident). If we are at 10 M, this alone is 3x.
- Confidence high that it is neutral-or-better; gain depends on T1 (+0.2 to +0.7% when the anneal is the main engine).

### T3. Chain-preserving moves: cut at weak edges, move whole chains toward their Smith position, guided block insertion
Sources: b8(i),(ii); c1 (Or-opt2/3, double-bridge); c8 (composite ratio); a3 (`evalBlock` arc-guided block move, solver-anneal/main.cpp lines ~368-395).
- Structure: at kappa ~ 0.24n S-points per unit R, a random edge is worth ~40 - 0.46*kappa (negative on large tests) and a good one ~+70, so a good order is a
  sequence of chains; breaking a chain edge costs ~100 S-points while 1% of B is ~600 S-points on n = 500. Single-agent moves can only fix a chain's cost position by
  dissolving it edge by edge, which the anneal rejects once edges are good. That is the frozen-cost effect that lambda = 3 papers over.
- Move A (weak-anchored adjacent block exchange). Keep a list `weak[]` of positions k whose edge weight w(p[k],p[k+1]) = S - kappa*R is below the current 30th
  percentile (rebuild every 4096 trials, O(n)). Pick an index t, set b = weak[t]+1, a = weak[t-i]+1, c = weak[t+j]+1 with i,j in {1,2,3}: A = [a,b), B = [b,c) are whole
  chains. Delta: dC = O(B)P(A) - O(A)P(B) from prefix sums, three edges change and all three removed edges are weak by construction. Propose mostly when
  O(A)/P(A) > O(B)/P(B) (cost falls). The existing directed 3-edge exchange (lines 391-410) draws a, b, c uniformly, so it almost always cuts good edges.
- Move B (guided block insertion). For a random agent x and one of its top-K successors y (K = 8-12, by S - kappa*R), with y the head of its chain or len in 1..4:
  move the block [pos(y), pos(y)+len) to right after x (and the mirror: block ending at a top-K predecessor moved to right before x). This joins two chains with
  a known-good edge while keeping the block intact; our guided move (lines 425-428) moves a single agent only.
- Legality for block shifts lazily (T2): block A shifts by |B|, needs r[u]-pos >= |B| for u in A and pos-l[u] >= |A| for u in B; precedence via the successor bitsets
  already built for the beam (line ~474).
- Confidence medium. Estimate +0.3 to +1%, mostly on tests with large n and wide Smith spread; may also remove the need for lambda > 1.

### T4. Move mix as in the public solvers, with online operator weights
Sources: a2 (prior .16/.16/.09/.10/.10/.06/.06/.135/.135, adaptive weights), a3, b7 ("measure per-neighbourhood success and re-weight"), b6 #20.
- Distance of plain inserts/swaps: 65% within 6, 25% within 30, 10% anywhere in the legal range (ours: 1/2 uniform over the whole legal range, 1/3 within 10).
- Guided inserts in both directions (after a top-K predecessor / before a top-K successor) on every family at ~30-40% of moves; under a long anneal re-test this
  (the "guided more frequent: flat" result was measured inside 0.8 s epochs).
- Weight each operator by (improves + 0.3*accepts + 1)/(tries + 100), floor 4%, halve counters every 16k trials (a2 lines 217-235). This removes most per-family move tuning.
- Confidence medium; +0.2 to +0.5%.

### T5. Per-family parameter table keyed on exact N, filled from official per-test feedback
Sources: statement + a1 ("four final siblings with the same agent count and generator family"), b2.
- Legitimate and transferable: for each of the 25 preliminary tests we know N exactly inside the solver; siblings in the final set share N and family. Key a small table
  on N (fall back to the f50 / Q/n / symmetry features when N is unseen or ambiguous) and store per test the best of {lambda, T band, finisher seconds, guided share}.
- Fill it only from differences that exceed noise: per-test sd is 0.24, so require >= 0.6 points from one pair of runs or the same sign in 3 runs. We already have
  per-test official data for lambda 2.5/3/4 and for path-family settings. Seeds must not be tuned (b1).
- Confidence medium; +0.3 to +0.6% once T1 creates real per-family differences. Zero algorithmic risk.

### T6. Finisher alternatives if the beam is cut down (lower priority)
- Don't-look-bit sweep of path-preserving 3-exchange with segment length <= 30 (c3) and best-insertion scan per agent (c2): both deterministic, O(1) per candidate.
- Ruin-and-recreate as an SA move (b8(i): "remove connected elements and greedily re-add" is a standard top-3 Topcoder neighbourhood): remove a chain of 3-8 agents plus
  the top partners of its ends, reinsert each at its exact best legal position by the c2 scan, accept by Metropolis on the total.
- Confidence low-medium; these compete with the existing beam for the last 0.3-0.5 s.

## (e) Ranked top 5 (most likely to be worth >= 1% in total; estimates, not measurements)

1. **T1 single full-length anneal with a calibrated narrow temperature band, beam reduced to <= 0.4 s, limit 4.65-4.70 s.** Three independent lines point here:
   the leaderboard (913 reached at 4 MB by single-solution search; 900+ on first submissions), both public solvers, and our own long-anneal probes; and it is the one
   configuration never tested officially on the non-path families. +0.5 to +2%.
2. **T3 chain-preserving moves (weak-edge-anchored block exchange, guided block insertion).** Directly targets the cost/adjacency coupling that currently needs lambda = 3. +0.3 to +1%.
3. **T2 throughput (delta-form objective without log/exp, lazy legality, cheap best tracking).** Pure multiplier on T1. +0.2 to +0.7%.
4. **T5 per-N parameter table from official per-test feedback, including a lambda re-sweep after T1.** Transfers to the final set by the statement's own guarantee. +0.3 to +0.6%.
5. **T4 public-solver move mix with online operator weights.** +0.2 to +0.5%.

Not recommended: per-test seed fishing (b1; worth ~9 preliminary points, 0 final points), more beam width/time, Balas-Simonetti / hole DP (already dead ends), Beam-ACO (c5).

## (f) What was searched, and limits

- Codeforces: announcement 159049 and all comments (API, 11 Dec), recent-actions feed (no other blog on this contest), organiser blog lists, 11 earlier Huawei/ICPC threads,
  public standings and status (API). Other participants' source code is not viewable while the contest runs.
- Code hosts: GitHub repository search (unauthenticated; code search needs login and was not used), ideone (one paste, already known). Pastebin/gist: nothing found.
- Web search in English, Russian and Chinese (firecrawl, exa): no blog, Zhihu, CSDN, Luogu, cnblogs, Habr, Reddit or public Telegram mirror post about this problem.
  Closed Telegram/Discord/QQ groups are not searchable.
- All "why we are behind" statements in (d) are inferences from reading v10h against the sources; none was verified by running code (out of scope for this agent).
