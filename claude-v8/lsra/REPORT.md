# lsra: Layer-Shared Residual Assignment (Theorem 7 in theory/THEORY.md) — bound VERIFIED, method DEAD (13 Dec 2026, session b9223c85)
- Sandwich bound checked on ~4000 states (sp11/t10, nw9/s10) vs exact AP*: 0 lower-bound violations, 0 upper violations (non-penalty states).
  But on top-20 lists the direct broken-row/col completion almost never exists (99 % use the penalty fallback) -> M is heuristic in practice.
- Within-layer r(estimate, AP*) .83-.88 (DualSum alone .74-.79, .88 with one-pass dual tightening); noise sd 20-25 S-units vs layer sd 40-50.
- Tail 150, 9 sparse orders: LSRA W200 +0.096 % 0.44 s, W1000 +0.195 % 3.1 s, W4000 +0.310 % 16 s, W12000 +0.383 % 57 s
  vs tailbeam (exact per-state AP) W200 +0.232 % 0.76 s, W4000 +0.438 % 19.5 s; control (champion re-solve) +0.307 % 0.58 s, +0.392 % 1.85 s. KILLED.
- Deep tail (n/3) and lp16 edge copies: LSRA +0.10..0.27 % at 2-4 s vs control +0.59..0.82 % at 3.1 s.
- Follow-up FAIR test (tail/fair16.sh, lp16, 9 instances x 2 seeds): champion half time + champion re-solve of the last 2/3 at half time
  vs champion full time = -0.166 % mean (tail/fair16_667.txt). The deep re-solve gain is only extra compute + best-of-2. DEAD.
Files: lsra/ (LOG.md, results.txt, lsra.cpp, lsset.py, lsctl.py, chk.py, chk2.py, ord/), tail/fair16.sh, tail/fair16_667.txt.
