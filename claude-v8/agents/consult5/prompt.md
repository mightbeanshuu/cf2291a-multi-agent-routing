Round 5. Be strict and honest: no encouragement, no generic lists. If you think nothing is left, say so. Below are measured facts since your last answer.

PROBLEM (recap): permutation of all n<=500 agents; precedence DAG; position windows; hard budget Cost<=B. Cost = sum_k pin[p_k]*(L0 + sum of O of earlier agents) + const. Score = 100*(Q+G)/(Q+100(n-1)) * exp(-Cost/B) * exp(-0.002*E), G = sum S[a][b] over adjacent pairs (S in 0..100), E = sum R[a][b] over adjacent pairs (R in 0..1). 5 s limit, 25 visible tests, final = 100 tests (4 fresh seeds per visible test family). Smith order (O/pin ascending) minimises Cost; regret = extra cost of deviating from it.

OUR SOLVER: prefix beam in Smith-rank space. State = (placed set, last agent), dedupe on it. Children = first 128 unplaced ranks (200 on sparse). Ranking = prefix objective - regret/B + 0.5*lookahead (for every unplaced agent the best still-available in-link and out-link from 12-entry candidate lists in a rank band of 64-96, with successor auction prices). Width ~3000, two rounds, 4.7 s. Then annealer / LNS / window DP polish (they add +0.006 %).

OFFICIAL SCORES: ours 906.1 (three builds: 906.56, 906.14, 905.79; the spread is one sparse test that swings +-0.45). Leaders 914.4, rank 20 = 911.9. Leaders use 3-6 MB and 4.5-4.8 s. Other accounts reach 900+ on a first submission with 1-3 MB. Our own clean 200-line simulated annealing (block exchange + swap, O(1) deltas) scores 892.8 with ~0 MB. Our beam uses 30-140 MB.

PER-TEST: hard bound per test = 100*exp(-C_smith/B); sum over the 25 tests = 1145. Share of the bound we reach:
- dense unconstrained (8 tests, n 70-425, budget slack 1.47-1.7): 0.86-0.87, the same at n=70 and n=425
- windows only, 50-76 % of agents windowed (6 tests): 0.82-0.86, two of them 0.73 (their S values are simply lower)
- precedence m=2n (2 tests): 0.90, 0.92; m=4n (2 tests): 0.78; m=10n (2 tests): 0.74
- sparse (2 tests; about 8 strong links per row, planted Hamiltonian path with S 80-100 plus 2 % decoys, Q about 0): 0.69
- clustered / path-like (2 tests): 0.75-0.78
- S and R almost the same variable (1 test, corr 0.92): 0.47
- n=25 and n=70 tests: 0.74-0.78

OPTIMALITY CHECKS (local replicas that reproduce official per-test scores within about 1-2 %):
- m=10n test: beam width 800 / 3000 / 12000 / 50000 -> 27.502 / 27.523 / 27.5243 / 27.5243, and the width-50000 run exhausts the state space. Our 4.7 s result = 27.5243 = exact optimum.
- m=4n test: 30.06 / 30.17 / 30.29 / 30.289. Our 4.7 s result 30.23 (0.2 % below the asymptote).
- n=25 and n=70 tests: width 3000 = 50000 = 400000 = our result.
- dense tests: width doubling gives +0.05 % at width 3000 -> 6000 (26 instances: 965.2 / 967.8 / 968.7 / 969.7 / 970.6 at widths 300 / 750 / 1500 / 3000 / 6000 for round-0 config).
- Lagrangian position-layered relaxation (valid upper bound, regret lower-bounded): gap above our result: dense +2.7 %, windowed +2.8 %, sparse +9 %, clustered +7.9 %, S=R test +1.0 %. Calibrated (not a bound): dense +1.0 %, windowed +1.6 %, sparse +4.6 %, clustered +5.1 %. The same relaxation says +9 % on the m=10n test that is provably solved, and +0.5 % (calibrated) on the solved n=70 test, so it is loose.
- Move census on our final orders: every adjacent block exchange (span up to 200) and every double bridge (span up to 140): zero improving feasible moves on dense, windowed, m=4n, sparse; 1 on clustered (+0.05 %). Our annealer's own end states are also 4-opt optimal while 3.6 % below the beam on dense.
- 60 s of annealing on sparse tests (4 configs) ends below the 4.7 s beam (36.8-37.2 vs 37.37).
- Assignment relaxation with free adjacency, no regret term, rank band 64: dense +0.5 %..+1.9 %, sparse negative (band too narrow), i.e. our orders already use links up to 80-250 ranks apart.
- Hard budget binds nowhere (regret uses 4-32 % of B - C_smith).

YOUR IDEAS, TESTED:
- Exact adjacency-implied regret J(a,b) inside the lookahead list values: 225.37 -> 225.26 / 225.31 / 225.30 (theta 0.25 / 0.5 / 1). Negative.
- Candidate list exhaustion: happens in 0.10-0.55 % of lookups. Dead.
- Position-compatible predecessor-successor pair lookahead: the correction's spread across states of a layer is 6-54 % of the key spread, yet at equal width 357.06 -> 357.09 (11 tests) for 3x evaluation cost. Negative.
- Re-merge DP of subsequences, Balas-Simonetti k 6-12, exact windows 12-16, assignment neighbourhoods, LNS beam on windows of 32-200, recombination of 7 orders: all zero on beam orders.
- Sparse: narrow rank window + far top-K successors: 370.05 -> 369.46..370.36. Negative. AP patching: weak.
- Depth-dependent lookahead weight, lookahead weight 0.4/0.6, band 64/128, single round vs two rounds, five portfolios: all within 0.03 %.
- Clustered family with auction + gap penalty from the start: +0.4-0.6 % locally, +0.13 / -0.015 on the two official tests.

QUESTIONS (answer each, briefly, with a probability where asked):
1. Leaders are +0.9 % with 3-6 MB. Seven of 25 tests are provably or nearly solved by us, so they would need about +1.2 % on the other 18. Rank your hypotheses for what they do (with probabilities), and give for each ONE experiment that would confirm or kill it in under an hour.
2. Is there a formulation that is not "prefix beam" and not "permutation annealing" which could plausibly be +1 % on dense tests where both of ours stall? Describe it concretely (state, move/extension, evaluation) or say there is none.
3. Sparse and clustered families have the largest estimated room (4.6-5.1 %). Give the single best concrete algorithm for "sparse digraph with ~8 good out-links per node, planted Hamiltonian path at Smith rank + N(0, 0.1 n) noise, regret price on rank displacement". Pseudocode level.
4. Could a local replica be systematically misleading us (i.e. the official instances have structure our replica lacks)? Which statistic of the official tests should we still measure? We can measure any scalar per test through time/memory side channels.
5. Strict verdict: probability that any further work gains >= +2 points (0.2 %) official, and >= +5 points. Should we stop and choose the robust build?
Format: verdict first, then at most 3 actions ranked by expected points, then what to stop.
