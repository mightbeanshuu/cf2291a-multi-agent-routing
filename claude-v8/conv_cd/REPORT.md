# conv_cd: clustered hbLS at equal time — 17 Dec 2026 (agent run, saved by main session)

## Best change: rewritten hbLS = vectorised HB scan + edge-stop bounds + 2-way tournament on segment start
1. 4-wide float vectors (GCC/clang vector_size, no intrinsics), padded position arrays + float prefix sums; chosen move's dC recomputed in double.
2. Edge-stop bounds: per position min successor pos / max predecessor pos (no edge-list walk per move).
3. Tournament: short-segment start = better of 2 random draws by weaker boundary links (lk[i-1]+lk[i+len-1]).
Bit-identical to the scalar reference at fixed iterations except the tournament.

Equal-time A/B, SECS=1.85, NJ=3, 10 clustered copies (c6_1e c6_2e c19_1e c19_2e with m=n edges; f6_1-3 f19_1-3 m=0):
- relcl (exact release file) SEEDOFF=400, 16 reps: **+0.129 % se .029, 10/10** (per copy +0.03..+0.33)
- fin1 dev form hv7s2r SEEDOFF=200, 16 reps: +0.129 % se .021, 10/10
- scalar + tournament only (v0s2): +0.076 % se .033, 6/10
Gain mostly c6-type (+0.07..+0.33), smaller on c19. Peak MB 8.7 vs 8.6. Size 65426 B after ../m7/short.py
(renamed backward/positions/found/minRank -> Kq1-Kq4 and uint32_t -> U4 typedef to fit; nothing else outside hbLS changed).
Single call site behind unchanged gate (n>40, symmetric-S corr>.3): other families run identical code.
ARM speed, 12M iterations: c6_1 1.31/1.08 (8-wide)/0.99 (4-wide) s; c6_1e 1.80/1.44/1.39; c19_1e 1.59/1.38/1.35 -> 1.18-1.32x.
Speed alone worth +0.02 % (se .035); the tournament carries most of the gain.

## Files
Release candidate m7g_hr_short.cpp (md5 511afa01...), unshortened m7g_hr.cpp. Readable hbr.h (dev harness devr.cpp -DHR_DEV; knobs HR_SELR, VB=4/8, HR_PG/HR_PM).
port2.py (resolve knobs, minify, splice into m7g), port3.py (renames), then ../m7/short.py.
Cheapest fallback: scalar tournament only (~+0.08 %), ~150 B: replace `else i=ri(n-len+1);` with the 2-draw pick.

## Not verified by the agent
GCC compile (no GCC on the Mac; VM start was denied by the permission check, VM untouched); x86 timing; planted #9/#22 and dense not attempted.

## Other verdicts
Two-pass scalar scan slower (228 vs 200 ns/move). GQ/CF/LP exact or neutral on ARM; P2 slower. CSR edge lists: no gain.
Vector scan + edge-stop alone +0.019 (.035); fixed 10M iterations +0.006 (.019). 3-way tournament -0.001 (.013) / SELR +0.015 (.018).
Tournament on 50 % of picks +0.059 (.034). SELR scoring = same as boundary links (+0.086 vs +0.085). Tournament on link-move source -0.024 (.016).
On top of tournament: link prob 0.2 +0.022 (.028), 0.4 +0.006 (.021); macro prob 0.2 +0.052 (.024, 8/10, single 2-sigma -> rerun), 0.4 +0.002 (.026).

## Round 2 (18 Dec, agent, saved by main session) — base hr1, equal time SECS=1.85 NJ=3, same 10 copies, fresh seeds
Only holder: colder hbLS schedule T0 15->12, T1 6->5: +0.043 % (.029, 6/10, seeds 800, 16 reps); +0.049 % (.013, 9/10, seeds 900, 24 reps);
release file vs hr1 release +0.049 % (.011, 9/10, seeds 1000, 16 reps). Side check reinsertion temp 0.85x +0.035 (.012, 8/10). c6_2e watch: -0.06..-0.32 early, flat (-0.02/+0.01) last two.
Hotter worse: T1 8.5 -0.42, reinsertion 1.25x -0.22, T0 22 -0.08. Release m7g_hr_c1_short.cpp (md5 d348019f..., 65426 B, 8.7 MB).
Macro 0.2 on hr1: -0.007 (.023) -> earlier +0.05 was noise.
Others vs hr1 (16 reps): link-move neighbour 2-draw +0.014 (.015); macro start 3/10 draws -0.007/-0.001; macro end 3/10 -0.016/+0.008;
segment-length tournament -0.058 (.020); max short len 3/6 -0.014/-0.021; scan +-80 -0.047, +-180 +0.007; tournament after 30/60 % -0.002/-0.037;
link-move temp 0.8x/1.25x +0.016/-0.006; reheats 4 cycles -0.096; T1 4 +0.024; T0 10 +0.026 (one copy -0.31); reinsertion temp .7/.8/.9 +0.041/+0.046/+0.033.

## Round 3 (18 Dec, agent, saved by main session) — base hr1, weight on c6 copies with edges
New c6 edge copies (m=n, witness = hr1 seed-3 order, rewire seeds 11/12): conv_cd/inst/f6_{1,2,3}e{11,12}.in. 8 c6 edge copies, fixed 10M iterations (~judge #6), 12 reps, seeds 1300:
hr2 (T0 12/T1 5) -0.018 (.029, 3/8); reinsertion 0.8x -0.002 (.022, 5/8); link-move 0.8x -0.003 (.029, 3/8); T1 4 -0.016 (.021, 4/8); reinsertion 1.2x -0.111 (.029, 0/8); T0 20 -0.012 (.022, 3/8).
=> colder settings' +0.03..0.05 came from m=0 copies; flat/negative on edge copies. Nothing confirmed or combined.
Judge noise: one run on c6_1e/c6_2e varies 0.05-0.11 pt between seeds -> paired judge sd ~0.13; hr2's -0.18 on #6 ~1.4 sd (small real loss or noise; not worth risk).
New hbLS (hr2 settings) forced onto 12 sparse copies (hr2_ls.cpp), 6 reps, seeds 1200, SECS 1.85: -2.99 % (.24), 0/12 (gs -1.67 .. t10/t23 types -3.9). Does not close sparse gap.
No release file; hr1 (m7g_hr_short.cpp) stays base. Better #6 stand-in: c6 edge set + fixed iterations (devr.cpp -DHR_DEV, HBIT=10000000). Files: pin1.txt, sp1.txt, hr2_ls.cpp, inst/.
