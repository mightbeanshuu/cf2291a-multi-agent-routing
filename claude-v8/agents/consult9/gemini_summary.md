# Gemini round 9 (12 Dec ~08:40 UTC)
1. COST HORIZON CLIFF (very high): regret is charged vs unconstrained Smith order, so FORCED inversions (precedence u~>v with v Smith-earlier; deadline/window-forced) are charged when u is placed, and states that delay u look better at equal depth. Exact fix: use a feasible reference order b (or precharge the forced pairs); a pass-2 beam with b = pass-1 best. Test on precedence + windowed mirrors, confirm if >= +0.2 %.
   -> CHECKED: v14a1 reg = oR[t]*aP - pR[t]*aO over all unplaced Smith-earlier agents = HAS this bias. Built claude-v8/fx/fxa.cpp (ROUTE_FX bit1 = DAG closure, bit2 = window pairs r_x < l_y; precharged in Csm, subtracted from reg).
2. Lookahead blind spots: mask DAG-transitive/window-infeasible adjacencies (ALREADY: adjacency mask fbDag, window check in H), edge-gap cost (ALREADY: fbHG), 2-cycles/hub collisions on sparse, log calibration of alpha.
3. Reverse instance (ALREADY ~0) + sliding-window beam LNS (W 60-80, width 3k, overlapping sweeps) on top of beam outputs.
4. (P,last) dedup (ALREADY Zobrist), per-last cap (ALREADY noise), non-near-Smith planted test.
5. Budget shadow price when Cost/B > .95 (research3: budget binds nowhere).
6. Small n exact; DAG window propagation l_v >= 1+|anc(v)|, r_u <= N-|desc(u)|; exact MIP gap audit on n=25-60.
