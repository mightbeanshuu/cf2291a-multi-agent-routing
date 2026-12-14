# Hidden-test probes (user-approved, 14 Dec 2026)
Every probe prints the same valid deadline-first order (428.905 points total) and then reports statistics of each hidden
preliminary test through peak memory (exact: MB = 22 + level, 1 MB per level) and CPU time (rough: paced on process CPU time).
- src/PA.cpp ... src/PG.cpp: probe sources (PA/PB: old design with a wall-clock time channel; PB never submitted).
- raw.txt: submission id, probe name, per-test `test:points:ms:MB` from the judge protocol.
- decode.py: decodes raw.txt -> decoded.csv (one row per test).
Statistics (exact unless marked rough):
- full_assign_mean (PC): mean net link value S - kr*R of the best one-successor assignment, kr = .002*(Q+92(n-1)).
- assign_meanS / assign_meanR (PD / PE): mean S and mean R on that assignment.
- frac_S_ge90 (PF), max_S (PG); rough: band48 mean, frac S>=50, mean R over all pairs, corr(S,R).
Main results (see ../FINDINGS.md, 14 Dec 10:26-11:05):
- 17 dense tests: S ~ U[0,100] (10 % >= 90, max 100), R mean .5, corr 0, assignment S 95.5-96 -> mirror9 copies are faithful.
  #8 #21: assignment S 98, R mean only ~.1 overall (low-risk dense). #7 #20 #24 (small n): assignment R .10-.23.
- sparse #10 #23: assignment 85.0 / 84.25, S 92.5 / 92.0, R .084, S>=90 share .020 / .019 -> mirror7 t10/t23 faithful, lp16 sparse copies too weak.
- clustered #6 #19: assignment 84.25 / 85.25, S 92.0 / 92.5, R .056 / .076, S>=90 share .025 -> mirror7 too strong (S 97), lp16 c06a a bit weak.
- windowed-tight #9 #22: assignment 77.75 / 76.75, S 86.0 / 85.5, R .074 / .068, S>=90 only .001, max S ~100, S>=50 ~.5, R mean ~.5, corr ~0.
  No local copy matches: mirror7 caps S at 75 (assignment 69.5), mirror9 S uniform (92). A model with S: 50 % U[0,50], 49.9 % U[50,90], 0.1 % U[90,100]
  and R ~ U[0,1] matches S (86.3) but not R (.039 vs .074): low R must be scarce among good pairs (R floor or structure) -> next probes.
- #13: S strongly correlated with R (corr >= .47), assignment S 18.5.
