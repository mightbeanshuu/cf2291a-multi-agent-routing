# apn: assignment neighbourhood (Sarvanov-Doroshko / Gutin) on a path — 13 Dec 2026, session b9223c85 — DEAD (0 improvements)
Remove a non-adjacent set of positions (alternate parity, or 60 random independent sets), re-insert all removed agents into the vacated slots by ONE
max-weight assignment (value = lam*S + -.002 R to both skeleton neighbours - KAP * exact single-relocation cost/B; windows and skeleton precedence as forbids),
apply each assignment cycle separately with exact feasibility + score check. Hungarian verified (random order -> moves 134-138 of 138).
RESULT: on champion orders (lp16 t01a t14b s10a c06a t17a s23a t03a t15a) AND on the 2.9 %-worse twin-LS orders the optimal assignment is the IDENTITY
for every removal set, even with KAP=0 (links only). Both are assignment-neighbourhood local optima. This neighbourhood has no forced arc but still finds nothing.
(First version had the relocation-cost sign reversed -> spurious "gains" that were losses; fixed.)
