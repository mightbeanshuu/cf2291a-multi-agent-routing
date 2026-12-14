# splice: exact recombination theory (13 Dec 2026, main session b9223c85) — PROVEN, but ZERO gain -> DEAD as an operator
THEOREM 1 (exact splice). If orders A, B have the same prefix SET P after k positions, then A[1..k]+B[k+1..n] is feasible
(T of every suffix agent = L0 + O(P) identical; suffix positions identical -> windows hold; every precedence edge between P and the rest
points P -> rest in both) and its cost/links/risks equal the parents' except the one link at the cut. Best splice of K orders = O(nK^2) DP.
THEOREM 2 (corridor crossover). Any order whose prefix set at every depth lies between the intersection I_k and union U_k of the parents'
prefix sets is a valid recombination; the best one is an exact DP over (set,last) inside the corridor (contains both parents and all splices).
EXPERIMENTS (lp16 = edge copies; 8 champion orders per instance, k1clk clock 2.55, seeds 1-8, claude-v8/splice/ord/):
- splice.cpp: genuine cut points (prefix sets equal AND the segments since the last cut differ) are only 1-11 per instance over all 28 pairs;
  thousands of "cuts" exist but only inside stretches where the runs are identical. Splice = best-of-8 exactly on 16/16 (+0.000 %).
- symdiff.py: once runs diverge, 6 (dense t01a) .. 20 (sparse s10a) agents are displaced across a typical depth (90 %: 10..26), never closing.
- corr.cpp (2 parents): t01a near-exact (layers up to 1.16M states, 34 capped at 300k): optimum in the corridor = the better parent EXACTLY.
  s10a / t17a / t14b with cap 20k and parent paths force-kept: = better parent (or below). Without force-keep, prefix-value pruning loses the parents (-6 %).
CONCLUSION: near-optimal orders are "rigid": no mixture of two good orders beats the better one (consistent with dead EAX/union-arc beams).
Better solutions are a different basin, not a recombination; the level is set by the construction method, not by local or crossover repair.
Also: score decomposition of champion (gold/decomp): dense t01a link loss 5.7 %, risk loss 5.9 %, cost regret 1.9 % of B; sparse s10a link 18.7 %, risk 15.2 %, regret 4.9 %.
Files: splice/ splice.cpp corr.cpp cutinfo.py symdiff.py seeds.txt res_lp16.txt ord/
