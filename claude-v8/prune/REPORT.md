# Prune study (11 Dec ~23:45; agent report, saved by main session)
Reachable room (best known by 40 s runs, wide beams, grafts, polish) vs v14s at 4.75 s: clustered +0.70 % mean (C1 clu1/t06 +1.31, C2 clu1/t19 +0.37, C3 mirror7/t06 +0.41),
sparse +0.66 % (S1 t10 +1.00, S2 sparse5/t23 +0.75, S3 sparse5/t30 +0.24) -- NOT the 5 % / 4.6 % of the calibrated bound. Polish adds <= +0.07 %.
Fall-out of the best-known order from the beam: always early (k = 5-151, mostly < .15n), near miss (deficit .00002-.001); W 12000 drops it at the same depth.
Rank window never excludes it (2 of 5400 depths). Deficit component: clustered = lookahead (h_in+h_out -.002..-.004), C2 = links so far, sparse = regret cost.
Lookahead H vs realised future R: H differs between the two paths by <= .004 while realised futures differ by .005-.02 in the target's favour -> the lookahead carries
almost no discriminating information. Forced-prefix grafts: sparse decided in the first ~10 % of depth (K=.1n already reaches the target); clustered errors spread over all depth.
Key/child changes screened at W=3000 (lookahead weight ramps/constant, cost weight ramps, auction scale/frequency/samples, width schedule, early noise): best +0.08 %.
4.75 s checks: clustered auction x.5 +.015/+.039 % (noise); sparse auction x2 -.39 % (worse). No v14y built.
Conclusion: reweighting cannot help; needs a better estimate of future value. Files: claude-v8/prune/ (inst*, hv*, v.cpp, ana.py, err.py, best/, tr/, scr_*, cmp_*).
