# Rollout autopsy (saved by main session 12 Dec ~11:30 UTC) — NEGATIVE, no release
Beam partial-state ranking is weak (Spearman rho 0..0.66, median ~.3; ~0 at n/2 windowed/sparse and 3n/4 dense; completions repeatable rel .89-.97 -> real ranker blindness;
eventual winner often deep in the beam, e.g. rank 6414/7794 at 3n/4 on t14) BUT cheap: best-of-60 oracle completion beats the champion final by <= ~0.1 % (never on
precedence; windowed mostly <= 0; sparse n/4 +.4/.5 is width noise). Narrow rollouts are not predictive (W1 rel -.07..42, W16 .17..45); only W>=400 predicts, over budget.
Step 2 in-beam rollout reranking (M64 W32 d=n/2): beta 1 -0.26 % (2/23), beta 0 (cost only) -0.13 % (3/23; t10 -1.14), beta .08 -0.27 % (1/4, disk full). DEAD.
Files: claude-v8/roll/ (dev.cpp, mkdev.py, ana3.py, ab/, out/, LOG.md).
