# Speed round 4 (12 Dec 2026) — beam engineering speedups on v14Lb, identical output at fixed width
Workdir claude-v8/speed/r4/. Base = releases/v14a1/submission.cpp (= the beam of v14Lb; v14Lb = v14a1 + clustered gate,
rebuilt byte-identically by claude-v8/ls/build/build.py with FN=lsfn_b.h NOTE=' (T 15->6, scan +-120, guided .3)').
Harness: ../harness.py (FIXW=w: every fastBeam call at fixed width, no time cut-offs, prints a hash per beam output, exits after the beam phase).
Scripts: mk.sh (fixed-width build, -O2 -ffp-contract=off), cmp.sh BASE NEW W [tests] (identity of all beam hashes + paired cycle ratio,
median of R reps, 2 processes at a time), mkp.sh/prof.py (section timers), mkp2.sh/prof2.py (build sub-timers), mkpc.sh/pcrep.sh (SIGPROF PC sampler).

## Profile of the base (W=3000, s): props = candidate generation, aux = full lookahead recompute after each auction, build = child construction
t10 FBT 2.05 auction .015 aux .304 props .977 sel .166 dedup .037 build .491   (sparse)
t03 FBT 2.03 auction .007 aux .221 props .814 sel .189 dedup .044 build .715   (windowed)
t14 FBT 1.79 auction .004 aux .132 props .862 sel .202 dedup .038 build .522   (dense)
t18 FBT 1.94 auction .006 aux .200 props .737 sel .147 dedup .054 build .776   (precedence)
build split (t10): St copy .11, computeD .03, aux memcpy .27, updAux .20 (timers add overhead).
Survivors: 88 % of parents have >=1 candidate above the sampling threshold, the last survivor sits at ~50 % of the parent's list
=> lazy / bounded candidate evaluation cannot skip much (and the exact sample threshold needs every value). Not pursued.
Children per distinct parent: 1/0.58 => 58 % of children can take over their parent's lookahead arrays instead of copying.

## Steps (each: identical beam hashes on the mirror7 tests at W=3000; t13 has no beam)
- w1 (p1.py): candidate generation moved into a standalone template kernel fbGen<F> (F = inc | window check | preds | restricted),
  all inputs as restrict pointers / scalars (the in-function loop spilled ~15 stack loads per candidate and reloaded the global fbHT
  after every store). Uses D1==D2, K==0 (true for all defaults; env overrides now unsupported). Plain branch x1.17 (t10 t14 t01), restricted ~1.0.
- w2 (p2.py): predecessor test via CSR of nonzero (word,mask) pairs instead of scanning WD words (a direct-pred list was slower on t12/t25). +2-6 % on precedence.
- w3 (p3.py): lookahead arrays in a 2W slot pool; the last surviving child of each parent takes over the parent's slot (no memcpy),
  parents without children release their slot first. +5-10 %.
  w3 vs base, all 25 mirror7 at W=3000: 24/24 beam tests identical, geomean x1.106 cycles (whole process incl. setup).
- w4 (p4.py) DEAD: per-slot float G[x] = hV[x][qi[x]] + (lo[x]+auction[x]) so the kernel reads one float: identical, but x0.96 (slot +67 % bytes).
- w5 (p5.py): fullAux/updAux as standalone functions on restrict pointers (byte stores into qi/q1 no longer force reloads of every captured vector). +2.7 %.
- w6: memset of lo only over [minRank,n). ~0.
- w7: selection filter writes into a grow-only raw buffer (sel.clear()+resize(P) zero-filled P ints every layer). +0.6 %.
- w8: interleaved (o,p) pairs + single 8-byte store of (parent,t) in the kernel. ~0 (kernel is not issue-bound there).
- w9 (p9.py): fbFull fast path: per auction layer precompute each agent's top-2 out candidates and the float terms ov0-ov1, ov0+auction
  (same float values, same accumulation order). +3-4 %.
- w10: computeD: the 'first d >= nearEnd with slack[d]==U' scan (U == suffix min) is a per-layer constant -> cached with the cg list. +7 % on t12, else ~0.
- w11: software prefetch of the next parents' St / slot heads in generation and build. +1.6 %.
- DEAD: w12/w13 candidate compaction (all values to pm[], parent/t/reg only for candidates >= a guessed threshold from the first 1/16 parents,
  exact fallback = regenerate): identical, branchy x0.86, branchless x0.985 (W=3000), x1.003 (W=7000) -> store traffic is not the bottleneck here.
- DEAD: w14 prefetch of the whole parent slot before build: x0.994.
- w15: FBEMIT macro on one line (the minifier joins continuation lines -> the multi-line macro swallowed the kernel body in the packed
  release; caught by the new verify_min.sh = preprocessed-token equality of release vs its pre-minify source).
- w16 (p16.py): dead code removed (unused globals/params, K-neighbour 'good' path, unused lambda/locals) for size: packed 64292 B.
Profile at W=7000 on t10 after w11 (sample): kernel fbGen 44 %, fbUpd 17 %, fbFull 14 %, rest of fastBeam (selection, dedupe, St copy, computeD) 18 %, memmove 7 %.
fbFull is latency-bound on the two exact double accumulation chains (A, HO: ~4 cycles/agent), the kernel issues ~45 instr/candidate with all loads needed.

## Final: releases/v14Sa/submission.cpp (= r4/w16.cpp packed by r4/build.py; 64292 B; fakewin check 0 errors; minify-equivalence OK)
- Identity at fixed width vs v14a1 beam (FB hash lines of every beam call): 24/24 SAME at W=3000 (r4/id_w16_3000.txt), w11 24/24 at W=3000 and W=7000 (id_w11_*.txt); t13 has no beam.
- Speed (cycles, whole process / beam phase), W=3000 geomean x1.18/x1.19; W=7000 (w11) dense ~1.15, windowed 1.05-1.12, prec 1.13-1.36, sparse 1.14-1.17, clustered 1.15 (unused: gate bypasses beam).
- Validity ROUTE_SECONDS=1 on benchmarks/*.in: 24/24 valid. Peak RSS t10 at 4.75 s: 188 MB.
- Paired 4.75 s vs v14Lb (2 procs concurrent, loaded machine):
  mirror7 x seeds 1,2 (n=50): mean -0.004 +- 0.009 per test -> -0.10 +- 0.23 per 25-test set (noise; clustered tests, where the beam is not run, alone give -0.03/test).
  fresh sparse s10_1..8, s23_1..8 seed 1 (n=16): +0.066 +- 0.027 per test, 13 wins / 3 losses.
