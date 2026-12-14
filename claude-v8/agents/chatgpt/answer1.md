# ChatGPT (GPT-6.2) answer to prompt3 (11 Dec ~17:55 IST), condensed. Prompt = claude-v8/agents/gemini/prompt3.txt
Chat: https://chatgpt.com/c/6b1be9a8-d48c-83ee-9749-6e4c1969259a

Core claim: the SA loses because its proposals are random; make every proposal create 1-2 *chosen* good edges and keep the
other good edges by moving whole blocks. Wider beams / window DP / plain annealing schedules are not where the gain is.

1. Cost algebra (exact, O(1) with prefix sums of o and pin over the current order):
   D(A,B) = O(B)P(A) - O(A)P(B).  AB -> BA: dC = D(A,B).  A M B -> B M A: dC = D(A,M)+D(A,B)+D(M,B).
   Any permutation of k contiguous blocks: dC = sum over block pairs whose order is reversed of D(Au,Av). (cost matrix has rank 2)
   Only 3 (or 4) boundary links change -> dS, dR from 3-4 matrix reads, whatever the block lengths.
2. Edge-conditioned annealing: pick anchor a, pick b from candidate list of a (value V = S - 0.002(Q+G) R), build the AB->BA cut that
   creates a->b, and choose the third cut from bestIncoming[x] of the displaced neighbour so 2 of the 3 new links are candidates.
   Candidate lists: best out 24, best in 24, plus banded lists (Smith distance 16/48/96) and a few random.
   Also A M B -> B M A with candidate-chosen boundaries.
3. Energy in synergy units: dJ = dG - (H/B) dC - 0.002 H dE, H = Q+G (second order: - dG^2/2H). T0 from sampled worsening moves
   (median accepted at 35%); for a beam start test much colder. Table of -log(u) for the acceptance test.
4. Speed: evaluate before feasibility; O(n) only on accepted moves; window feasibility by range-min of left/right slack; precedence by
   scanning DAG edges of the smaller block (direct edges suffice when the current order is feasible).
5. Ejection chains with deferred acceptance (2-5 block moves evaluated against the original, greedy chain, commit only if total > 0);
   "virtual block" version: 8-12 blocks, never touching the array until commit.
6. Adaptive contraction: glue hard-to-replace links into blocks (block ratio O/P obeys Smith too), anneal the block order, expand, anneal.
7. Mobility: inversion penalty = pin_i pin_j |rho_i - rho_j| -> light agents move far for free; use a cost radius, not a rank radius.
8. Ceiling: beam effective loss 16.0/link vs assignment 13.8/link -> +1.7% -> ~920 if all of it were reachable. 911-914 "clearly
   plausible", 915-920 needs most of the headroom, 950 "unlikely, not ruled out without Q,U,B".
   Rigorous bound recipe: tangent linearisation of log at H0 + assignment with a dummy node (+ ordering LP with triangle cuts offline).
9. Likely SA design errors (their top 3): random proposal distribution, no unrestricted block moves, no compound acceptance.
   Others: reversal moves (destroy directed links), temperature in raw log units, lists by S only, rank-distance limits, hard feasibility.
