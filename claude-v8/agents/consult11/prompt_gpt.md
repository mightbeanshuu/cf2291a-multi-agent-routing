FRESH START. Heuristic optimization contest problem (Codeforces-style marathon, 5 s CPU, 256 MB, C++ GCC 14 x86-64 Windows/msys2, NO #pragma optimize/target allowed, source < 64 KB). I need ONE structural idea worth about +0.8 % per test. Please read everything; all numbers are measured, not guessed.

=== PROBLEM ===
Order N <= 500 agents (a permutation). Agent i: Q_i (0..100), output length O_i (0..50000), input price pin_i, output price pout_i. Directed matrices S (gain 0..100) and R (risk 0..1); only CONSECUTIVE pairs count.
T_k = L0 + sum of O over earlier agents. Cost = sum_k pin[pi_k]*T_k + pout[pi_k]*O[pi_k] (a single-machine weighted-completion-time term: Smith ratio O/pin; adjacent swap dC = O_i*pin_j - O_j*pin_i). Hard constraints: precedence DAG (M <= 5000 edges), position interval [l_i, r_i] per agent, Cost <= B.
Score per test = 100 * (Q+G)/U * exp(-Cost/B) * exp(-0.002 E), G = sum S over consecutive pairs, E = sum R over consecutive pairs, U = Q + 100(N-1). Equivalent objective: log(Q+G) - Cost/B - 0.002 E. So: an asymmetric Hamiltonian PATH problem (edge weight ~ S_ij/(Q+G) - 0.002 R_ij) coupled to a global scheduling cost.
25 preliminary tests (final: 100 fresh siblings). Families (test ids): dense 1,2,11,14,15,24 (24 is n=70); windowed 3,4,9,16,17,22; precedence 5,8,12,18,21,25 (2n..10n edges); clustered 6,19; sparse 10,23; low-synergy 13; small 7 (n=70), 20 (n=25).

=== WHERE WE ARE ===
Our best: 907.86 / 2500. Leaderboard: #1 914.6, #10 913.3, #50 911.5. Gap ~7 points = ~0.28 points/test = ~0.8 % per test.
Leaderboard evidence: many people jumped +8..+12 in ONE submission (900-905 -> 911-912), at random times over 90 hours (independent discoveries of one idea). With the jump, their peak memory typically grows from 3-7 MB to 18-60 MB, CPU stays 4.5-4.8 s. Several 913-914.4 entries use only 6-7 MB total.

Our champion: prefix beam search. States = partial orders; candidates for the next position = steered successors of the last agent + Smith-frontier agents + agents whose window is closing. Width ~4-7k locally (~12k cap). Per-state lookahead table H (~2.7 KB per state: best remaining link value per unplaced agent etc., fully recomputed every 8 layers, Hungarian/assignment steering) is ESSENTIAL (without it -1.6 %). Then simulated annealing polish. On clustered tests (corr(S_ab,S_ba) > 0.3) a heat-bath segment-insertion annealer replaces the beam. Peak memory 160-188 MB.

=== MEASURED FACTS ===
1. Judge speed: judge CPU / our dev Mac (Apple Silicon) = 2.59x for our beam at fixed width. Micro-benchmarks on the judge: pure float ALU = 1.41x slower than the Mac; random gathers over 160 MB = 2.7x slower. => on the judge our beam is MEMORY-BOUND. A memory-saving speedup of 1.11x locally measured 1.30x on the judge.
2. Compute sensitivity (official): half time -1.89 pts, quarter time -5.22 -> our method's asymptote ~910. Per test, % gain per doubling of time: #10 1.0, #6 0.8, #23 0.45, #17 0.42, #3 0.39, #18 0.37, #14 0.34; tests 1,5,7,8,9,11,16,19,20,21,22,24,25 converged (<= 0.1 %/doubling).
3. Small tests are converged/likely optimal: n=25 and n=70 give identical scores at beam width 12k / 100k / 400k with different seeds. So the gap is in the n ~ 250-500 tests.
4. Per-test best over all 31 of our official runs sums to 909.08 -> no per-test mix of our variants reaches 915.
5. Loose upper bounds: assignment (AP) bound on synergy+risk is 5-6 % above us on dense, 7-10 % windowed, 17-26 % precedence (constraints ignored -> loose). Cost is within 0.8-2.3 % of the unconstrained Smith optimum (5 % on sparse). On dense t01: our per-link average S = 84.8; AP bound G/(100(n-1)) = 0.957.
6. Beam ranking autopsy: Spearman correlation between a partial state's beam score and its best completion is only 0..0.66 (median 0.3); the final winner was often deep in the beam (e.g. rank 6414 of 7794 at depth 3n/4). BUT an oracle that picks the best-completing state among 60 sampled states beats our final by only <= 0.1 %; in-beam rollout reranking lost 0.13-0.27 %.
7. Melt test: starting simulated annealing FROM the beam's solution: at the temperature where SA can move, it leaves the beam's basin and refreezes at the from-scratch level (-1.4 %); at low temperature it keeps the solution but cannot improve. Our LS does 6 M moves/s, 195 M exact O(1) insertion evaluations/s and still loses 0.85-2.9 % per family to the beam (except clustered).

=== WHAT FAILED (measured; please don't propose these unless you explain why our test was wrong) ===
- Any local search after beam+SA: Or-opt, 2/3-opt variants, k-opt depth 8 (LK-style), ejection chains, block/chain SA (-3..-12 %), exact bitmask DP over 10-16 scattered positions, Hungarian position reassignment: ~0 accepted moves.
- Balas-Simonetti displacement-bounded exact DP, K = 6..12, on our outputs: <= +0.08 %. Iterated window DP from the Smith order: -6..-10 %.
- Insertion beam (fixed insertion order, exact subset objective): -6 % even ignoring windows.
- Assignment-based cycle cover + patching: dead.
- Forced local search on every test instead of the beam: 879.7 officially (-28).
- Beam speed micro-optimisation (1.2x): ~+0.15 officially. Sparse candidate expansion, per-last diversity caps, set bucketing (97 % of states are distinct sets anyway), wider caps: noise.
- Rollout reranking, forced-inversion precharge in the cost lookahead (+0.02 %), many parameter retunes (flat).

=== QUESTIONS ===
A. What single structural idea most plausibly explains +8..+12 points in one submission with memory going 3-7 MB -> 18-60 MB, or 914 at 6-7 MB, given everything above? Be concrete: data structure, state definition, evaluation function, what is stored per state, and why it would beat a 160 MB prefix beam with a 2.7 KB per-state lookahead.
B. Given the judge is memory-bound (ALU 1.4x, random memory 2.7x slower than our Mac), what beam/state representation would you use? Exact layout, bytes per state, how to keep a strong lookahead without a per-state 2.7 KB table.
C. Is there a decomposition we are missing, e.g. exploit that Smith ordering nearly fixes positions so the problem becomes "assign agents to position slots + choose links", or a Lagrangian/AP-guided construction, or a two-level search (clusters of agents with near-equal O/pin)?
For each idea give: expected gain, a cheap kill-test we can run in < 1 hour, and implementation details precise enough to code. Rank by expected gain x probability.

=== UPDATE AFTER A FIRST ROUND OF IDEAS (all measured) ===
- Memory compaction of the beam (8-byte candidates instead of 24, per-state lookahead slot cut from 6n+16 to 2n+16 bytes): judge throughput +16 % at fixed width, official +0.57 mean over 2 runs (908.63 / 907.87). Now beam judge/local = 1.71x vs pure-ALU 1.41x, so only ~1.2x memory headroom remains; a further filter that wrote only 10-20 % of candidates to memory gave 1.00x on the judge.
- Profile per kept beam state (local ns): candidate generation ~220 (~45 instructions/candidate, ~100 candidates/state), selection ~110, child build ~230 of which the incremental lookahead update ~105 (ALU/dependent-load bound even in L1), auction/full recompute ~60.
- Tree-diff / Euler-tour beam (single mutable state + apply/undo): cost model from measured numbers says 12-19 % SLOWER on the judge (3.5 apply+undo per leaf per layer vs one update per kept child). Not built.
- Sliding-window beam re-optimisation of contiguous 64-position windows of the final order (protected original, lookahead): +0.03 % on one test with far more compute than allowed; 0 elsewhere.
- Transitive window tightening (l_i >= #ancestors, r_i <= N-1-#descendants): -0.01 % (noise). Our lookahead already removes edges that are impossible by precedence (reverse or with an intermediate) and by windows, and uses a cost-coupled link value.
- Re-tuning 55 parameters at the judge's real compute budget: all flat.
Given all this, I need a genuinely different idea, not a variant of the above.