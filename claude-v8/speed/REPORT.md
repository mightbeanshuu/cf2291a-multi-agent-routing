# speed agent report, saved by main session 12 Dec ~10:45 UTC
releases/v14Sa = v14Lb + beam engineering only: 1.15-1.2x faster, byte-identical beam output at fixed width (24/24 at W=3000 and 7000). 64292 B, winerr 0, valid 24/24, peak 188 MB.
Speedup per family (W=3000/7000): dense 1.12-1.26, windowed 1.05-1.20, precedence 1.12-1.36, sparse 1.15-1.26. Achieved widths +11-15 %.
Score at 4.75 s: mirror7 50 pairs -0.10 +- 0.23 per set (noise); fresh sparse 16 pairs +0.066 +- .027 per test (13/16).
Ceiling: candidate loop ~45 instr/candidate (44 %), lookahead updates 31 % (exact double-sum order), selection/dedup/copy 18 %, memcpy 7 %. Lazy/skip can't remove much.
Files: claude-v8/speed/r4/ (w16.cpp, p1-p16.py patch chain, build.py, verify_min.sh, cmp.sh, ab.sh, res/), LOG.md.

---
# b3/ — beam efficiency round 3 (15 Dec 2026, from basin/REPORT.md) — work dir claude-v8/speed/b3/

Base = basin/big.cpp (T17 release beam, caps exposed as BIGSEC/BIGW). bigd.cpp = same + stderr width log.
JUDGE CONVENTION: the release binary ignores ROUTE_CLOCK (FINDINGS 15 Dec), so judge-equivalent = ROUTE_SECONDS=1.85
(beam then gets ~1.6 s local). k x judge = ROUTE_SECONDS=1.85k with BIGSEC=1000, BIGW=2e6 (no caps; width is
time-calibrated as in the release). 2 seeds, 2 processes in parallel, machine shared with other agents (load ~2-3).
NOTE: basin's "judge-emu" column (ROUTE_SECONDS 4.75 + CLOCK 2.55) ran the release at ~2.5x judge compute.

## 1. Gain curve (gc.sh, gc1.txt): mean of 2 seeds, % vs 1x
| inst | n | 1x pts | 2x | 4x | 8x | avg beam width 1x / 8x |
|---|---|---|---|---|---|---|
| f02 | 350 | 43.2943 | +0.192 % | +0.230 % | +0.236 % | 3000-4100 / 35000 |
| f05 | 390 | 30.9814 | +0.081 % | +0.151 % | +0.270 % | 3300-4900 / 40000 |
| f12 | 390 | 31.3421 | +0.294 % | +0.477 % | +0.554 % | 2750-3250 / 34500 |
| f18 | 445 | 31.2688 | +0.099 % | +0.507 % | +0.444 % | 3050 / 32500 |
| f25 | 420 | 31.1548 | +0.336 % | +0.488 % | +0.512 % | 2 rounds of 850-1130 / 2x 16000 |
| mt03 | 440 | 35.7258 | +0.074 % | +0.084 % | +0.162 % | 2600-3900 / 34000 |
| mt15 | 425 | 44.0273 | +0.187 % | +0.204 % | +0.258 % | 3000-3800 / 31000 |
| mean | | | **+0.181 %** | **+0.306 %** | **+0.348 %** | |
Seed-to-seed spread at 1x is up to 0.36 % (f05), so single cells are noisy; the mean curve is the signal.
=> a 2x faster beam is worth ~+0.18 % per headroom test, 4x ~+0.3 %, 8x ~+0.35 % (about the basin fixed point).
The curve is concave: most of the converged gain sits in the first 4x.

## 2. Where the time goes (macOS `sample`, v8 build -O2 -g, FIXW=6000, f18; consistent with lean/ and speed2/ profiles)
fbGen<13> (candidate generation, restricted/window-mask path + preds + lookahead term) 44 %; fastBeam body (selection
scan, hash dedupe, child creation, computeD, hp/ha stores) 19 %; fbFull (full lookahead recompute for ALL states
every fbAG=8 levels after the auction) 18 %; fbUpd (incremental lookahead per child) 12 %; nth_element 4 %; memmove 3 %.
Earlier rounds (speed/ r4, speed round 2, speed2/) already removed every identical-output micro lever they found
(branch-free gen, SIMD gen, fused threshold, maintained lookahead indices, ...). Their best = speed2 v8 (p5+p7+p8).

Survivor structure (big_o.cpp, FIXW 2000): of the children that survive a level, the fraction whose Smith offset
(# unplaced agents skipped in the parent's candidate list) is < 8/16/32/64/96: f25 .31/.51/.74/.93/.98, f02
.31/.53/.80/.97/.99 -> the full D2=128 window matters (7 % / 3 % of survivors beyond offset 64).
ORACLE for exact per-parent early stop: even knowing the final cut-off exactly, a parent could stop generating only
after its last surviving candidate: needed/generated = 0.66 (f25), 0.50 (f02) -> a perfect bound would cut gen by
34-50 % (= 15-22 % total); any real (valid) bound is far looser (speed round 2 pr1: parent bound prunes 0-1.3 %).
=> there is no exact 2x in this beam: gen is ~6 cycles x 128 candidates x W per level, and every phase is 12-44 %.

## 3. Exact speed-up port (b3/v8.cpp = speed2/v8_unshort.cpp + the 3 basin diffs, BIGSEC/BIGW knobs)
FIXW=2000, 2 interleaved reps, min time, beam hashes for every round:
f25 1.069x, f18 1.058x, f12 1.076x, mt03 1.070x, f05 1.066x, f02 1.083x, mt15 1.094x; geomean 1.074x; ALL IDENTICAL.
(speed2 reported 1.09x on its set; official pair 402212173/402212251 was -0.32, i.e. noise or memory: +26-30 MB.)
By the gain curve a 1.07x speed-up is worth ~+0.02 % per headroom test: below any measurable bar.

## 4. Inexact variants at the SAME judge-equivalent time (ROUTE_SECONDS=1.85, release caps BIGW 12000 / BIGSEC 4.5)
Binary b3/v8k.cpp = v8 + env knobs: KD2 (dense candidate window D2, default 128), KAG (auction + fbFull period, 8),
KW1 (wall/tight-budget mode: one beam round in round-2 lookahead mode instead of forced 2 rounds), KHT (lookahead
weight for non-sparse, 0.5; 0 = no lookahead). Sparse-iid (#10/#23) has its own constants, so KD2/KAG/KHT do not touch it.
Fixed-width speed (FIXW 2000, f18/mt15/f02): D2 64 1.05/1.25/1.27x, D2 96 1.01/1.13/1.14x, AG16 1.08/1.14/1.06x,
AG32 1.13/1.21/1.11x, KHT=0 1.56/-/1.37x. None of the cheap knobs reaches 1.5x except dropping the lookahead.

Round 1 (ev.txt, seeds 1-3, 25 copies, % vs release big.cpp, mean per family; H = 7 headroom, D = 7 other allf
dense, N = 11 non-dense incl. sparse):
| variant | H | D | N | all |
|---|---|---|---|---|
| v8 exact 1.07x | +0.035 | -0.010 | +0.064 | +0.035 |
| D2 96 | +0.001 | +0.008 | +0.056 | +0.027 |
| D2 64 | -0.051 | -0.045 | +0.016 | -0.020 |
| AG 16 | +0.013 | +0.037 | -0.061 | -0.012 |
Noise floor: on sparse copies D2 is a no-op, yet the same binary shows -0.40..+0.48 % per copy (3-seed means), and
dense cells move +-0.1..0.2 %. All four rows are noise; D2 64 leans negative (loses the far survivors).

Round 2 (ev2.txt, NEW seeds 4-7, % vs v8 at the same time; f25 w1 vs v8 over seeds 10-17):
| variant | fixed-W speed | H (7) | D (af01/04/14) | N (c06a,t06,t19,t13,a09_2,a22_2) |
|---|---|---|---|---|
| no lookahead (KHT=0) | 1.37-1.56x | **-0.870** | -0.724 | -0.251 |
| D2 64 + AG 32 | ~1.3x | -0.058 | -0.083 | +0.015 |
| AG 32 | 1.11-1.21x | +0.053 | +0.022 | +0.078 |
| wall single round (f25 only) | 2x width on #25 | f25: +0.008 (8 seeds); with round 1: +0.04 % over 14 seeds | | |
-> The lookahead is worth ~6x its cost; never trade it for width. Wall single round: noise (round 1's second answer
and its G estimate are worth as much as the doubled width). D2 64: negative in both rounds. AG 32: small positive in both
rounds -> round 3 checks AG 32/64/inf on 21 non-sparse copies with 4 more seeds.

Round 3 (ev3.txt, seeds 21-24, 21 non-sparse copies, % vs v8 at the same time) — auction + fbFull refresh period:
| variant | H (7) | D (7) | N (7 non-sparse) |
|---|---|---|---|
| AG 32 | +0.072 | +0.008 | -0.033 |
| AG 64 | +0.050 | -0.014 | -0.042 |
| AG inf (auction only at level 0) | +0.038 | -0.008 | +0.002 |
Pooled AG 32 over rounds 2+3 (8 seeds): H **+0.060 %**, D +0.009 %, N +0.010 % (se ~0.025 % per family mean).
-> refreshing the auction every 8 levels is worth about its own cost: removing it (AG inf) is neutral, AG 32 converts
its ~15 % time saving into ~+0.06 % on headroom copies, exactly what the gain curve predicts for 1.15-1.2x. Below the
+0.1 % bar.

## Conclusion (b3)
- Gain curve (judge-equiv 1.85 s, 7 headroom copies): 2x +0.18 %, 4x +0.31 %, 8x +0.35 % per test. Concave; a real
  2-4x beam would be worth ~+0.2-0.3 % per dense headroom test (~0.5-1 total officially if it held on all dense tests).
- Exact speed-up: none beyond the existing speed2 v8 port (1.07x identical on all 7 copies, ~+0.02 %). The oracle
  bound for exact early stop in fbGen caps even a perfect bound at 15-22 % of total time.
- Inexact trades at equal time: lookahead removal -0.87 % (H); D2 64 negative; D2 96 / AG 16 / wall single round noise;
  AG 32 (or AG inf) +0.06 % H, neutral elsewhere. Every variant lands where the gain curve predicts for its speed-up
  minus its per-node loss: there is no 1.5-3x hidden in the beam's knobs.
- Nothing reaches +0.1 % on headroom copies, so no submission source was prepared. If wanted anyway, the cleanest
  candidate is v8 + AG 32 (non-sparse only; sparse keeps fbAG=8): change the static `fbAG=8` default to 32 in the clean
  release body (sparse rounds already reset fbAG=8), expected ~+0.06 % on n>=390 dense tests, ~0 elsewhere; speed2's
  v8 shortened build is speed2/v8s.cpp (62998 B), so the combination fits under 65535 B.
- The +0.35 % converged gap is not reachable by making this beam cheaper per node; it needs ~4x more nodes per
  second, which the profile (44/19/18/12 % split, ~6 cycles/candidate) does not allow.
Files: b3/gc.sh gc1.txt (gain curve), fx.sh fx_v8.txt (identity/speed), big_o*.cpp (survivor/oracle instrumentation),
v8.cpp v8k.cpp (knobs KD2 KAG KW1 KHT), ev.sh evlist*.sh ev.txt ev2.txt ev3.txt evsum.py (equal-time evals).
