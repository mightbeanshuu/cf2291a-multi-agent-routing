# speed agent report, saved by main session 12 Dec ~10:45 UTC
releases/v14Sa = v14Lb + beam engineering only: 1.15-1.2x faster, byte-identical beam output at fixed width (24/24 at W=3000 and 7000). 64292 B, winerr 0, valid 24/24, peak 188 MB.
Speedup per family (W=3000/7000): dense 1.12-1.26, windowed 1.05-1.20, precedence 1.12-1.36, sparse 1.15-1.26. Achieved widths +11-15 %.
Score at 4.75 s: mirror7 50 pairs -0.10 +- 0.23 per set (noise); fresh sparse 16 pairs +0.066 +- .027 per test (13/16).
Ceiling: candidate loop ~45 instr/candidate (44 %), lookahead updates 31 % (exact double-sum order), selection/dedup/copy 18 %, memcpy 7 %. Lazy/skip can't remove much.
Files: claude-v8/speed/r4/ (w16.cpp, p1-p16.py patch chain, build.py, verify_min.sh, cmp.sh, ab.sh, res/), LOG.md.
