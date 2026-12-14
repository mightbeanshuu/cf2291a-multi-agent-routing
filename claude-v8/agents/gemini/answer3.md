# Gemini answer to prompt3 (11 Dec ~17:55 IST), condensed. Chat: https://gemini.google.com/app/a210bb89b5a80208
(The second follow-up in the older chat errored twice; this is a fresh chat with claude-v8/agents/gemini/prompt3.txt.)

Why local search on the beam order fails: window-16 DP only permutes 16 fixed agents (7.5 strong partners each) while the beam chose from
60-100; SA polish sits at its own 893 equilibrium (too cold = blind, too warm = melts).

Six SA design errors worth ~2%:
 1. blind random proposals instead of candidate-list, 2-edge-guided proposals (random 3 new links all elite: ~1e-5);
 2. segment reversal (destroys L-1 directed links) - drop it for L>=3;
 3. O(n)/O(d) work on rejected moves (95-99% of moves are rejected);
 4. HARD window/DAG rejection -> frozen chain on 46-71% windowed tests; use soft penalties (ramped) or zero-shift moves
    (equal-length block swaps, 3-way node cycles);
 5. temperature not scaled per instance (one link changes ln(Q+G) by 1e-2 at n=25, 5e-4 at n=450);
 6. candidates ranked by S instead of the linearised value S/(Q+G) - 0.002 R.

Architecture (2.5 MB, 100-250M evaluations claimed): sentinels START/END; packed {s,r} matrix; cached curS/curR per position; prefix
sums prefO/prefP updated only over the changed slice; candidate lists out/in K=24-32 ranked by value - eta*meet_regret (eta .5-.8);
DAG lists + closure bitsets; log table.
 Objective for SA: ln(Q+G) - C/B - 0.002E - lam_win*Vwin - lam_dag*Vdag - lam_bud*max(0,(C-B)/B); Vwin = total window overshoot,
 Vdag = number of violated edges. Lazy: when feasible, reject on the plain delta before touching windows/DAG.
 sigma_e = 50/(Q+G) + 0.002; T from 0.6 sigma_e to 0.002 sigma_e (exponential); lam from 0.05 sigma_e to 4 sigma_e in the last 20%;
 n<=120: 6-12 restarts; n>120: 1-2 long runs + 0.2 s deterministic polish.
 Move mix: 35% 2-edge-guided AB->BA (any length), 20% candidate 1-node insert, 15% candidate or-opt L 2..24, 15% candidate swap /
 equal-length block swap AMB->BMA (|A|=|B|<=5), 10% 3-way node rotation, 5% uniform bounded moves.
 Pseudocode for the guided AB->BA and all O(1) delta formulas are in the chat (AB->BA: dC = O(B)P(A) - O(A)P(B);
 AMB->BMA: dC = (O(B)-O(A))P(M) + (P(A)-P(B))O(M) + O(B)P(A) - O(A)P(B); 3-cycles likewise).
 Direct DAG edges between the two blocks are an exact check when the current order is feasible.

Ceiling: with P(loss<=z) = z^2/(200 alpha beta) and regret/B ~ 3 rho (sigma/n)^2, optimum has regret/B = edge loss/4;
 beam total loss .137, cost-aware assignment .121 -> 905*e^.016 = 919.6; true optimum over the 25 tests ~915-919.
 950 needs +0.0485 per test = below the relaxed bound by 30 points -> "mathematically impossible on this instance model".

Tricks: (1) meet_regret(u,v) from Smith prefix sums -> light agents are wildcards; rank candidates with it; (2) closure + window
tightening, and forbid pairs that can never be adjacent (desc[u] & anc[v] non-empty, or windows cannot be consecutive);
(3) two-stage G estimate before building lists (matters on corr(S,R) test); long block moves merge clique fragments;
(4) move-operator weights by phase.
