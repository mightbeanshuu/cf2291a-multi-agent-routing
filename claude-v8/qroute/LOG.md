# qroute — Lagrangian q-route (position-indexed path) relaxation kill test (13 Dec 2026)

## Setup
- Base: frag/k1clk.cpp (= compact/c5.cpp + ROUTE_CLOCK; champion v14K1 beam). Patch: patch.py -> q.cpp; packaged with
  speed/r4/build_sc.py (same pipeline as k1clk), clang++ -O2. Paired runs vs frag/bin/k1clk at ROUTE_CLOCK 2.55.

## Step 1: q-route DP (qr.h) + diagnostics
- Arc set: per u top-K=12 successors by w=alpha*S-.002R (precedence/window-compatible) + next KS=4 Smith ranks (KT=16).
  Nodes (k,a) allowed for max(l_a, #ancestors) <= k <= min(r_a, n-1-#descendants). Backward DP with 2-best/distinct-successor
  (no u->v->u). Polyak subgradient, lb = model value of a known order; theta halves after 5 non-improving iterations.
- Cost model c(v,k) = F*(pin_v*Tb(k) + O_v*Pa(k+1)) - c(v,refpos v), Tb = ref-prefix O mass, Pa = ref-suffix pin mass.
  F=.5 is exact at the reference order but gives only HALF the true displacement regret (t10 champion: model regret .025
  vs true .049). F=1 gives the exact single-move regret -> default F=1.
- qdiag (standalone, champion order from frag/orders as lb, 300 its, F=.5):
  t10 n=450: bound .8604 vs champion model .8049 -> gap .055 = 4.9 S-units/link (6.7 % of W/link 72.8; AP gap was +14 %).
             Still 120 agents unvisited / 111 multi-visited after 300 its (not converged). 7.3 ms per DP (KT=16).
  t01 n=275: bound .6014 vs .5928 -> gap 1.2 S-units/link (1.4 %). 2.8 ms per DP.
- In-solver (after the W=300 calibration beam, lb = its order): t10 150 its = 1.10 s local = 2.80 s judge clock. 80 its ~1.5 s judge.

## Step 2: (a) beam heuristic PM += beta*V(k,t) (no lambda correction), sparse
- Time is NOT free: control (QR run, beta 0) at 80 its: t23 -1.2 %, -0.95 % (beam rounds lose their time budget).
- With QR time excluded from the clock (QRFREE oracle), 6 sparse x 2 seeds:
  ctl +0.063 (se .113) | beta .25 +0.047 (.097) | beta .5 +0.038 (.105) | beta 1 -0.265 (.116). No signal even with free time.
- With lambda correction (h = V(k,t) - sum of placed lambda, the proper completion bound), free time, 6x2:
  beta .5 -0.058 | beta 1 -0.535 | replace-H beta 1 -0.705 | beta .2 +0.246 (n=12) -> extended to n=32: +0.096 se .067.
  beta .25 200 its +0.207 se .131 (n=12); ref=calibration order (QRT) beta .25 no corr -0.124. Control (free) n=24 +0.021 se .096.
  => (a) is at best ~+0.08 % over control WITH FREE TIME. Not a pass; real time cost makes it negative. (a) DEAD.

## Step 3: (b) constructor (offline qdiag, t10, 300 its, F=1)
- F=1 bound .8212 vs champion .7796 (model) / .7810 (true lin) -> gap 3.64 S-units/link (5.0 %).
- q-path at best lambda: 133 agents missing. Repair (first occurrence + best insertion): lin .649; + or-opt(1-3, +-60, 4 rounds) .689
  vs champion .781 (-12 % of the linear objective). (b) DEAD.

## Step 4: (c) q-route arc reduced costs replace/max the AP reduced costs used by beam steering (gARC)
- Forward+backward DP at best lambda; rc(u,v) = best - max_k [F(k,u excl pred v) + w + node(v,k+1) + V(k+1,v excl succ u)]
  for the KT candidate arcs (others keep the AP value). Mean rc on t10 = 52 S-units (cap 100).
- Free time, sparse: max(AP,Q) +0.229 se .118 (n=12); replace +0.241 se .116 (n=12) -> extended n=32: +0.162 se .078.
- Real time (QR inside the clock), sparse 6x2: 30 its rc-replace -0.016 (se .143); 30 its K=8,KS=3 -0.131 (.112).
  Free-time 30 its +0.010: quality needs ~50-80 its (bound at 30 its 7.9 S/link vs 5.2 at 80).
- Speedups: AP-dual warm start lambda_v = -(u_v+v_v) from asgnBuild (30 its: gap 7.93 -> 6.34 S/link; 50 warm ~ 80 cold);
  theta0 .5 best; contiguous arc weights 8.2 -> 5.15 ms per DP (n=450, KT=16). 50 its + fwd/arc pass = 0.30 s local = 0.75 s judge.
- q5 (warm, 50 its, rc replace), 2 seeds:
    real:  sparse +0.006 (se .059, n=12) | dense +0.053 (.049, n=4) | prec -0.074 (.028) | win +0.001 (.097)
    free:  sparse +0.180 (.124, n=12)    | dense +0.024 (.043)      | prec -0.123 (.031) | win +0.178 (.150)
- q6: QR time taken from the post-beam polish instead of the beam (fbEnd += QR time, capped at limit-.25):
    sparse n=12 +0.255 (se .117) -> extended to n=32: +0.056 (se .072). Its control (QR run, no steering, same shift): +0.019 (.175).
- Note: rows fb05/fctl were run before the QRFREE patch took effect (they are real-time, not free).

## Offline bound vs champion (qdiag, 300 cold its, F=1, KT=16; gap = bound - champion model value, S-units per link)
  t10 3.64 | t23 3.83 | t01 0.51 | t14 0.96 | t05 5.77 | t18 6.16 | t03 1.20 | t17 2.16
  (AP cycle-cover room on sparse was ~12 S/link; the position-indexed q-route closes ~2/3 of it on sparse.)
  Never converged: 76-147 agents unvisited and 68-120 multi-visited at the best lambda after 300 its.
  DP time (KT=16): n=450 sparse 5.2 ms (optimized) / 7.2-7.5 ms (first version); n=275 dense 2.8 ms; prec 1.6-1.9 ms; win 3.2-3.9 ms.
  Repair of the best q-path: lin .65/.63 (t10/t23) vs champion .78; on t05 the repair is .508 vs .513 but infeasible (windows).

## Verdict: DEAD (all three uses). No release built.
- (a) V(k,last) heuristic: no gain even with free time (best +0.096 % se .067, n=32); large beta hurts (-0.3..-0.7 %).
- (b) constructor: repaired q-paths are 12-20 % worse in linear objective and ignore precedence; dead.
- (c) q-route reduced costs as beam steering: the only real signal, +0.16 % (se .078, n=32) on sparse WITH FREE TIME;
  precedence is negative even free (-0.12 %). Paying for 50 subgradient its (0.75 s judge) erases it (+0.006 % real;
  +0.056 % with the time moved out of the polish). Would need ~5x faster convergence/DP to have a chance and even then
  the free-time ceiling (+0.16 %) is right at the PASS line.
