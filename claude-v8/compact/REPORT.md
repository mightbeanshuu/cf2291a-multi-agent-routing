# compact beam (saved by main session 12 Dec) — SHIPPED as v14K1 (908.626 official, 2-run mean 908.25)
c5: candidate record 24 B -> 8 B (float rel. to per-layer offset + uint32 parent<<9|t; regret recomputed exactly for kept children);
lookahead slot 6n+16 -> 2n+16 B (qi/q1 byte arrays removed, lo+hV+auction folded into one exact int16 per rank; 0 mismatches vs float recompute); no memcpy before auction layer.
Bytes per state per layer n=450: ~5.3 KB -> ~1.9 KB. Full-run peak RSS 183/153/157 -> 112/87/92 MB (t10/t03/t15).
Local fixed-width speed W=2000 0.988x, W=8000 1.075x. JUDGE probeC1 vs probeW2000s 1.136x median / 1.161x sum. Fixed-width quality +0.010 % +- 0.013.
Judge/local CPU ratio: C1 1.71 vs w16 2.11 vs ALU 1.41 -> ~1.2x memory headroom left.
Dead: per-parent top-K cap (0.64x locally); c7 candidate-stream filter (probeC2: judge 1.00x).
Files claude-v8/compact/: p1..p7.py patch chain, c1..c7.cpp, harness.py, mk.sh, cmp.py, mkprobe.py, chk.sh, LOG.md.
