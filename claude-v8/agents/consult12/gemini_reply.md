# Gemini consult12 reply (12 Dec ~21:00, after retry) — summary
Only ONE idea survives its own checks: Directed EAX memetic GA.
- Sentinels START/END -> directed Hamiltonian cycle. Population P=40-64 from narrow noisy beams (W 32-64, S' = S + N(0, 4-6^2)).
- AB-cycles via f(u)=prevB(nextA(u)); 1-AB e-sets (cap 15-20/pair), later Block/Rand 2-4 cycles.
- Subtour merge: rotate break points with O(1) internal Smith cost update Cint(a+1)=Cint(a)+pin_za*OC - O_za*PC; insert into gap k with dCost = Cint + PC*prefO[k] + OC*suffPin[k]; scan gaps within +-40 of composite ratio.
- Windows: soft penalty + greedy repair; precedence: reject violating cycles, clamp gaps.
- Nagata replacement (child replaces A_i iff better). ~250k crossovers in 3.8 s.
- Claim +0.4..0.9 % on dense/sparse/windowed. KILL TEST: dense t01 > 49.05 and t14 > 46.75 (>= +0.3 % above 48k-width beam), still climbing past 2 s; else dead.
- Rejected itself: per-state exact AP lookahead, rectangular AP LNS, Carpaneto-Toth B&B.
Prior related result: bat2 EAX of the BEAM's own orders (few, similar parents): ~6 AB-cycles/pair, best child +0.072 %, ~0 after anneal (v14b2b official 907.315). NOT yet tested: full population GA from diverse narrow beams over the whole budget.
