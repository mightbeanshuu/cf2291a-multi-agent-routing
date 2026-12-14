# EJC: Lin-Kernighan / ejection-chain probe for 2291A (14 Dec)

Code: ejc.cpp (binary ./ejc). Usage: `ejc IN START|smith OUT A|B secs seed maxDepth K Lmax tol` (env BRA/BRB = breadth per level, NOESC=1 disables escalation).

- Mode A = cyclic ejection chain: agent x1 leaves position p1, goes next to a top-K W-neighbour (after one of its top preds / before one of its top succs, Smith-rank distance <=100), ejecting the occupant, which goes on likewise; closed state = ejected agent drops into p1 (k-cycle of agents over k fixed positions). Exact O(k^2) cost delta from position prefix sums; LK open-gain gate = closed gain + reduced cost of the two closure links > -tol. Depth escalates 8->16, breadth {8,5,3,2,2,1..} (+3 per escalation on first levels).
- Mode B = or-opt LK: chain of block moves (len 1..Lmax=30), each step must break a link that the previous step created as a by-product (forced link), LK tabu (removed links can't be re-added; added links can't be broken unless on the frontier), open-gain gate G + c(forced link) > -tol, c = reduced link cost bestOut(u)-W(u,v) >= 0. Candidate moves per broken link (u,v): insert block starting with a in topSucc(u), insert block ending with b in topPred(v), move block starting at v after p in topPred(v), move block ending at u before s in topSucc(u). O(1) gain per move via prefix sums (delta_cost = O_X pin_Y - O_Y pin_X). Final chain checked for window/precedence/budget exactly, accepted only on exact objective gain.

## Sanity (cold from greedy-feasible Smith order, ms7e/t10_e1, 10 s)
- start 2.107 -> A: 31.095 (321 improving chains, depths 2-9, rejExact 0, converged at 2 s); B (br 3,2,1 depth 6): 30.792 (305 chains, mostly depth 1-2). Champion 1.85 s = 36.900. So the moves work and the linearised gains agree with the exact score (0 exact rejections).

## Probes on warm starts (champion 1.85 s orders)
- Mode A (cyclic ejection) on ms7e/t10_e1: strict LK gate (tol 0) dies at depth 1-2 (61k evals); tol 20/60/200/1000/1e9 (pure breadth DFS, depth up to 16, 90M evals in 30 s): 0 improvements, 0 positive-gain closed states even ignoring feasibility (best closed linear gain -34 W units). A-family is dead on warm orders.
- Mode B (or-opt LK, br 4,3,2,1, depth 6->10 escalating, 330M move evals / 30 s): 0 feasible improvements on t10_e1 and t15a. BUT many chains with positive linear gain that violate windows: t10_e1 5484 such states (best +239 W units, all window violations, 0 budget, 0 precedence), t15a 480 (best +93; 477 window, 3 precedence). On nowin/a01 (no windows): 1 improving chain, +0.014 %.
- Added window-repair steps (when the state violates windows, candidates also include moving the violating agent / a block of length <=8 ending or starting at it back into its window; REPAIR=2 keeps frontier moves too): still 0 feasible improvements on t10_e1 / t15a in 30 s (96k / 7k positive-but-window-infeasible states, best +359 / +93 W units).
- Windows: ~20 % of agents windowed (p10 width 26-47, min 2-8) on lpd10/ms7e; nowin has none.

## Full matrix (30 s per run; results/A.txt, results/B.txt; A uses tol=200, B uses REPAIR=2 br 4,3,2,1 depth 6->escalating)
Scores = local_scorer points of the output order. pct vs that start.

| copy | start | champ pts | A final (pct, chains) | B final (pct, chains, depths) |
|---|---|---|---|---|
| lpd10/t15a | 1.85 | 43.76792 | +0.0000, 0 | +0.0000, 0 |
| lpd10/t15a | 4.7 | 43.81049 | +0.0000, 0 | +0.0000, 0 |
| lpd10/t01a | 1.85 | 48.54240 | +0.0000, 0 | +0.0000, 0 |
| lpd10/t01a | 4.7 | 48.54240 | +0.0000, 0 | +0.0000, 0 |
| ms7e/t10_e1 | 1.85 | 36.89989 | +0.0000, 0 | +0.0000, 0 |
| ms7e/t10_e1 | 4.7 | 37.42005 | +0.0000, 0 | +0.0000, 0 |
| ms7e/t23_e1 | 1.85 | 35.96769 | +0.0000, 0 | +0.0000, 0 |
| ms7e/t23_e1 | 4.7 | 35.98683 | +0.0000, 0 | +0.0000, 0 |
| nowin/a01 | 1.85 | 49.22219 | +0.0000, 0 | 49.22916 +0.0142, 1 (d1, span 13) |
| nowin/a01 | 4.7 | 49.20962 | +0.0000, 0 | 49.23839 +0.0585, 2 (d4 span130, d6 span85) |
| nowin/a15 | 1.85 | 44.57660 | +0.0000, 0 | 44.58263 +0.0135, 1 (d2 span74) |
| nowin/a15 | 4.7 | 44.58139 | +0.0000, 0 | 44.58427 +0.0065, 2 (d2 span66, d4 span99) |

Warm average over 12 runs: A 0.000 %, B +0.008 % (max +0.0585 %; vs the better of the two champion orders on a01 it is +0.033 %). All B gains found within 0.15 s; nothing after.

Cold (greedy-feasible Smith start, 30 s) raw strength vs champion 4.7 s:
| copy | smith start | A | B | champ 4.7 |
|---|---|---|---|---|
| t15a | 22.59 | 41.10 | 42.96 | 43.81 |
| t01a | 27.83 | 45.94 | 47.44 | 48.54 |
| t10_e1 | 2.11 | 31.10 | 33.40 | 37.42 |
| t23_e1 | 2.73 | 30.53 | 32.02 | 35.99 |
| a01 | 24.45 | 46.77 | 48.95 | 49.24 |
| a15 | 20.23 | 41.60 | 44.26 | 44.58 |
(A cold chains depth 2-13, mostly 7-9; B cold chains depth 1-8.)

Extra checks:
- Blocked chains: on windowed copies B finds thousands of positive-linear-gain chains, all rejected by windows (0 budget, ~1 % precedence). They are gross violations: best t10_e1 (4.7) +230 W units = 16 agents out of window by 376 positions total; with total violation <=2 positions the best is +28 W (0.07 %), t01a <=2 positions +4.7 W (0.01 %). Repair steps (REPAIR=1/2) did not convert any into feasible gains.
- FEASSTEP variant (every intermediate state must be window/precedence-feasible, br 6,4,3,2,1): converges in 1-2 s with 0 gains on all four windowed 4.7 orders (results/fs*.txt).

## Verdict: DEAD
Warm average far below +0.05 % (A 0.000, B 0.008); no copy reaches +0.15 %. The only signal is on no-window copies (+0.006..+0.059 %, 1-2 chains of depth 1-6, span 13-130, found within 0.15 s), i.e. the champion orders sit a hair off an or-opt-LK optimum when there are no windows; worth at most a cheap 0.1-0.2 s B pass at the end on no-window inputs, not a new mechanism.
