# Gemini round 8 (12 Dec ~07:45 UTC) — full code transcribed to claude-v8/llm/gem8.cpp
Diagnosis: two-scale energy stiffness. Breaking a top-8 link costs ~1.5e-3, while a few Smith ranks of cost is only ~1e-5..5e-4. Blind proposals rarely land on top-8 successors (1.6 % at one boundary), so at low T 99.9 % die. Reheating melts the tour and the chains re-lock in Smith-bad spots. The prefix beam's blind spot: it judges a chain by its head ratio, not its composite (Sidney) ratio.
Primitives: adj_block_swap(a,b,c) has dCost = O(Y)P(X) - O(X)P(Y), and all directed non-reversing 3-opt moves are special cases. swap_blocks(i,j,p,q) has dCost = O(C)(P(M)+P(A)) - O(A)(P(M)+P(C)) + O(M)(P(A)-P(C)). Precedence is checked on direct edges only (smaller side). Run the Metropolis test BEFORE the feasibility checks.
Top-24 candidate lists filtered by transitive closure (anc/desc bitsets) and window compatibility.
Moves: candidate-edge 3-opt 35 % (double-candidate / composite-ratio target / local); ratio-guided natural chain relocation 25 %; equal-length non-adjacent block swap 20 % (windows); ratio-local single node 15 %; short reversal 5 %.
Chain repr: keep a flat permutation and run a periodic Sidney chain sweep (split at the weak quartile, slide each chain to its rho position +-10).
Temperature: T_start = 2.5*50/(Q+G), T_end = min(2e-6, .002*d_link), exponential. Soft budget penalty ramp 5 -> 250, cap 1.04B -> B.
Schedule: DROP the beam. 5 ILS cycles (kick of 4-8 forced block moves from the best, re-anneal from .45 T_start), then a 0.35 s cold polish.
