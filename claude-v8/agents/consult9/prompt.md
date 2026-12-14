Round 9 — we need a fresh hypothesis. Full context:

PROBLEM: order N<=500 agents. Per-test score = 100*((Q+G)/U)*exp(-Cost/B)*exp(-0.002E). G = sum S[a_i][a_{i+1}] (adjacent synergy, S in 0..100), E = sum R[a_i][a_{i+1}] (adjacent risk), U = Q+100(N-1). Cost = sum_k pin_k*T_k + pout_k*O_k with T_k = L0 + sum of O of earlier agents (1||sum wC: Smith order by O/pin minimises cost; cost of an order = Smith cost + sum over inverted pairs (u before v, v Smith-earlier) of O_u*pin_v - O_v*pin_u). Constraints: precedence DAG (M<=5000), windows [l,r] on positions, Cost<=B. Equivalent objective: maximise log(Q+G) - Cost/B - 0.002E. 25 official tests, 5 s each, 256 MB. Families: dense S, windowed, chains/precedence, clustered S (block structure), sparse S.

OUR SOLVER (official 907.86, rank ~170; rank 1 = 914.6, rank 10 = 913.3): prefix beam in Smith-rank space (exact committed inversion cost, per-state future-link lookahead table, Hungarian reduced-cost steering), ~7k width, then SA polish. On symmetric/clustered-S tests (corr(S_ab,S_ba) > .3) we now skip the beam and run a heat-bath segment-insertion annealer (+0.6 % there).

MEASURED FACTS (local mirrors + freshly generated instances of each family, paired runs):
- Beam is saturated: 10x compute on windowed tests +0.155 %; 4x on dense ~+0.1 %; sparse is the exception (4x: +0.6-0.9 %, 2x: ~0).
- Planted test: we plant a hidden near-Smith window-feasible order scoring 0-3 % above our solution; our beam beats the planted order in 24/24 cases.
- Every local search we built (swap/insert/or-opt/2-opt/block exchange/double bridge/ejection chains/Hungarian position reassignment/subset DP/heat-bath segment insertion/ruin&recreate/EAX recombination of 10 diverse beam solutions/CMSA/Lagrangian DAG/Sidney contraction/Sinkhorn) is 1-5 % BELOW the beam standalone (except clustered) and adds ~0 as a polish after the beam. No improving 4-opt move exists on beam outputs.
- A valid Lagrangian upper bound leaves ~1-2 % per test, but the planted test suggests most of that is bound slack.
- Leaders: #2 = 913.0 at 3 MB memory, #1 = 914.4 at 7 MB, climbing steadily over ~15 submissions. A parent-pointer beam of width ~1000 also fits in ~4 MB, so they may run a beam.
- Our per-test official points: 1:47.96 2:43.72 3:35.10 4:32.91 5:29.98 6:38.15 7:32.12 8:39.79 9:29.31 10:36.76 11:46.72 12:27.51 13:25.29 14:46.76 15:44.28 16:36.13 17:33.19 18:30.07 19:40.21 20:29.28 21:41.24 22:29.81 23:35.97 24:47.79 25:27.84.
- Families (from local mirrors): dense, light windows ~20 % (1,2,11,14,15,24[n=70]); windowed m=0, 47-76 % agents windowed (3,4,9,16,17,22); precedence m=2n/4n/10n with windows (5[m=4n],8[2n],12[10n],18[4n],21[2n],25[10n]); clustered symmetric S, only 13-17 % of S>=50 (6,19); sparse S, 9 % of S>=50 (10,23); low-synergy/risk-correlated (13); small n (7[n=70, windowed], 20[n=25]).

QUESTION: The leaders are +0.8 % above us on average. Given that our beam beats planted solutions and every local search, where could +0.8 % come from? Please consider seriously:
(a) A modelling/objective subtlety we might be missing (is maximizing log(Q+G)-Cost/B-0.002E per test exactly right? Cost <= B hard vs soft? integer/rounding effects? 1-based windows? anything in the score definition that rewards a different trade-off, e.g. deliberately spending more budget for gain?).
(b) Families where a completely different exact/structured method dominates (precedence-heavy m=4n..10n: DP over the DAG's ideals/antichains? small n exact B&B? the low-synergy test 13?).
(c) The lookahead/heuristic quality of the beam (what evaluation would a 3-7 MB beam use to beat ours by 0.8 %?).
(d) Anything else. Rank hypotheses by plausibility and give a concrete cheap local test for each to confirm or kill it.
