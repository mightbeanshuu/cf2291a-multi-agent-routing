# Rollout / prefix-portfolio study (12 Dec ~00:30; agent report saved by main session)
Note: mirror7 t10/t23 are byte-identical to sparse5 t10/t23.
Seed noise v14s3 at 4.75 s: sparse 10 cases 372.72 vs 371.52 (single instances up to 1.1 %); clustered 6 cases 229.07 vs 229.37.
Prefix portfolio (P narrow W300 beams with lambda / noise / lookahead variants, force main beam through best 0.1n prefix): end-to-end 371.72 vs base 372.72/371.52
(portfolio costs 1.1-1.7 s, main width 6900 -> 1800-3900). Two full beams keep best: 371.92/372.05 (= base).
Predictability: 8 sparse instances x 7 prefixes forced at 4.75 s (65 runs): mean rank corr of final score with narrow-pool score .13, with W300 completion .12,
W1000 -.17, W2500 +.15. Completions of the same prefixes at W 300/1000/2500 are mutually uncorrelated (rho -.09/-.03/-.06). Free-portfolio PF rule +.085 %;
oracle best-of-7 +.38 % (sparse), +.15 % (clustered). Prefix effects persist at full width (repeat runs close) but only a near-full-width completion reveals them.
Clustered: rho .04 / .08; random forced prefix -.05 %. Ideas 2 (rollout correction) and 3 (learned correction) not built: their target has ~0 rank correlation.
Conclusion: the 4.75 s result is a draw over prefix x width with sigma .3-.5 % per instance; no cheap future-value estimate exists; one wide beam is best.
Files: claude-v8/rollout/ (pf.cpp via mk.py, run.sh, frc*.sh, ana*.py, pool/, res/).
