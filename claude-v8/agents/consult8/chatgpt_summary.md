# ChatGPT round 8 (12 Dec ~07:40 UTC) — ratio-aware chain local search
Diagnosis: coordinated-move barriers. Moving single agents destroys internal chain links (losing 2 links of S=80 at Q+G=40000 = -.004 > a 0.3 %B cost gain), so the basin is locally optimal under short moves but not under long block moves. 907.1 -> 914.6 needs about 0.82 % of B in uniform cost cut.
Core exact delta: moving block X past adjacent block Y (AXYD -> AYXD): dC = P_Y*W_X - P_X*W_Y (P = sum O, W = sum pin; prefix sums -> O(1) for any length). 3 boundary edges change. dF = log1p(dG/(Q+G)) - dC/B - .002 dE.
Feasibility O(1): windows via RMQ of slack H_t = r - t over X (>= |Y|) and L_t = t - l over Y (>= |X|); precedence: min over X of succMin[t] (earliest successor position) > k. Rebuild tables only on accept.
Non-adjacent exchange AXYZD -> AZYXD: dC = d(X,Y)+d(X,Z)+d(Y,Z), with d(U,V) = P_V W_U - P_U W_V. General: any permutation of K segments = sum of crossDelta over inverted segment pairs.
Insertion: for a block, scan ALL boundaries with exact delta (<=500 evaluations), not random targets.
Multi-resolution blocks 1-3 / 4-8 / 9-24 / 25-64 / 65+; cut preferentially at weak edges (weak = S/(Q+G) - .002R relative to alternative succ/pred).
Cut-relink-relocate: for an excellent unused edge u->v, join the chain ending at u with the chain starting at v, then place the result.
Move mix: exhaustive block insertion 35 %, top-successor-guided relocation 25 %, block exchange 15 %, weak-boundary long chain 15 %, 4-block reconnection 10 %. T = tau/(Q+G), tau 2-5 cold, 10-25 escape, 30-60 perturb.
Time splits to test: beam 4.0 / LS .8, 2.5 / 2.3, 1.0 / 3.8, LS only.
Systematic VND: for len in {1,2,4,8,16,32,64}, find the best relocation of that length; if none improves, perturb. About 41 M candidates for all lengths at n=500.
Code: chain_search.cpp offered as a download (not fetched). Ablation plan R8-A..G.
