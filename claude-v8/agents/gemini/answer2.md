# Gemini follow-up answer (11 Dec ~13:30 IST), condensed
It withdrew two earlier claims (1/(Q+G) distortion; sparse cycle cover) after our measurements. Four hypotheses for the +1.8% gap:
1. Non-adjacent hole assignment (M=20-45 holes, exact linear values, LAP, verify exactly). -> ALREADY TESTED (claude-v8/assign.cpp): 0 accepted moves on v12c orders. Dead.
2. The gap sits on the sparse/clustered tests and #13 (+18..25 points on 5 tests): a position-tethered beam built from scratch with a dead-end penalty (penalise every unplaced agent whose unplaced strong in-degree is 0); claims 97-98% strong links, R .15 are reachable. Not yet tested.
3. Budget shadow price on "9 tight tests". -> stat7/stat8 show the budget never binds officially (orders keep >95% of the room). Dead.
4. Its own estimate of the iid dense optimum: +1.5..+2.8% above 896.9; 950 cannot come from dense tests without hidden structure.
Also: #13 sign flip (high-S/high-R links are net negative once G is large; work on the residual S/(Q+G) - .002R).
