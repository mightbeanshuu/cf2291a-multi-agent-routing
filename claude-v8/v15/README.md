# v15 harvest base (15 Dec 2026)

v15 = harvest base m7_unshort.cpp + speed2 v8 exact patches + memory trims + fbAG default 32 (non-sparse).
Built for the existing harvest pipeline: same table encoding, same `log/NAME.json`, same `releases/harvest/NAME.cpp`.

## Files
- `v15_unshort.cpp` : the new base (made by `patch15.py` from `claude-v8/speed2/v8_unshort.cpp`).
- `gen15.py` : fork of `harvest/gen.py` (table hook). Adds `hvT` (input is a table test, or HV_W set) and per-test pair `(3,A)`.
- `mk15.py` : drop-in for `harvest/mk.py` (same arguments). Base `v15_unshort.cpp`, generator `gen15.py`, extra minifier `short3.py`,
  `HV_REL=1` by default (getenv debug hooks stripped), temp files in `v15/tmp/` (no clash with a running harvest).
- `nxt5_v15.sh R` : `harvest/nxt5.sh` with `mk15.py` (same rnd5/ann5 draws).
- `short3.py` : third macro pass (34 identifiers -> 2-letter macros), pays for the +1.5 KB of the speed patches.
- Checks: `idcheck.sh` (pinned-mode identity vs current), `ab15.py` + `pool.py` (paired A/B, raw rows in `ab_raw.txt`),
  `valid.sh` (validity on every copy), `speed_mem.txt` (fixed-width speed / RSS).

## What changed vs the current base (m7_unshort + harvest/gen.py)
1. speed2 v8 (p5 maintained lookahead indices, p7 trimmed gen loop, p8): identical output at fixed width.
2. Memory: lookahead slot pool 2W -> W+2 slots (peak use <= surviving children <= W; a child is dropped if the pool were ever
   empty, never observed), back-pointers `hp` int -> uint16 (W <= 12000), p5 index rows packed (J1|J2<<4, HK <= 15).
   Net: fixed-width RSS -10 % vs current (v8 alone was +25-30 %).
3. fbAG (auction + fbFull refresh period): 32 for every non-sparse-iid beam on the release path, 8 for sparse-iid.
   TABLE TESTS KEEP fbAG = 8 (the period every banked result was found with) unless the row sets pair `(3,A)`.
4. Sparse beam time: NOT changed. In m7 the sparse-iid beam already ends at min(fb0+4.5, limit-0.2) (judge: ~4.55 s,
   soft target ~4.4 s); spx's "4.2 -> 4.45 / .4 -> .25" refers to the dev source (k1t/spx base). In m7 `FBSECSP0`
   is the CLUSTERED (pathFam) beam deadline (4.2 = measured split vs the annealer, FINDINGS 13 Dec 16:50), so it is
   left alone. Pinned sparse tests (#10/#23) print and exit right after the beam anyway (no post-beam LS).

## Results (15 Dec, Mac, judge-equivalent ROUTE_SECONDS=1.85, paired, both arms built by mk15 with the bank table)
Copies are not table tests, so these A/Bs measure the RELEASE path (what #13 and the small tests run in a table submission).

v15t vs current (curt = m7 + harvest/gen.py + same table), 16 seeds (tags r1+r2 in ab_raw.txt, `python3 pool.py r1,r2`):
| family | copies | pairs | mean % | se | peak RSS cur / v15 |
|---|---|---|---|---|---|
| dense headroom (f02 f05 f12 f18 f25 mt03 mt15) | 7 | 112 | -0.006 | 0.013 | 99 / 89 MB |
| dense other (af01 af04 af08 af11 af14 af16 af21) | 7 | 112 | -0.015 | 0.009 | 72 / 64 MB |
| sparse (gs10a gs23a faithful, s10a, e23) | 4 | 64 | -0.001 | 0.063 | 93 / 88 MB |
| clustered (faith f6_1, f19_1; annealer path, no beam) | 2 | 32 | +0.008 | 0.036 | 9 / 9 MB |
| planted (a09_2, a22_2) | 2 | 32 | -0.027 | 0.021 | 82 / 74 MB |
| #13 (h13a) | 1 | 16 | +0.008 | 0.010 | 103 / 101 MB |
| small (f07, f20) | 2 | 12 | 0.000 | 0 | 25 / 23 MB |
| ALL | 25 | 380 | -0.008 | 0.012 | |
Decomposition, 10 seeds, dense H/D + planted + #13: speed+memory only (curt -> v15 with fbAG 8) +0.012 % (se .010;
H +0.027, D -0.009, planted +0.032, #13 +0.011); fbAG 8 -> 32 on top -0.001 % (se .007; H -0.001, D -0.003, #13 +0.010).
=> b3's fbAG=32 "+0.06 % on headroom" does NOT reproduce (70 pairs, -0.001 +- .014); the exact speed-up is worth ~+0.01 %.
Everything is inside +-1.5 se of zero. Note: at ROUTE_SECONDS=4.75 locally (2.5x judge compute, width at the 12000 cap)
f18 gives 31.330 (v15) vs 31.455 (cur), deterministic -> fbAG=32 can cost at large widths; not judge-equivalent, but a reason
not to expect anything from item 2.

Pinned (table) mode: bit-identical outputs v15 vs current on 12 pinned configs (`idcheck.sh`: plain W, lam/hg/hb/Gest,
width switch, lam switch, triple switch on sparse s10a, ann codes 4-7 on clustered c06a/t19, PG/PT codes 8-9 on a09, W 11695).
Fixed-width beam time (`speed_mem.txt`): 1.06-1.10x faster than current (v8 alone 1.00-1.08x); RSS -8..-11 % (v8 alone +20-30 %).
Validity: 82/82 copies valid (`valid_v15t.txt`: allf, faith copies, faith/cl f6/f19, gap2 inst, lp16, ms7e, sp2 gs*, mirror9 small + t13).
Peak RSS at 4.75 s (width cap): t13 116-117 -> 98-107 MB, h13a 100 -> 92, f18 90 -> 80.
Size / compile (Apple clang 17, -std=c++20 -O2, sequential): f26.cpp (current round) 65135 B 5.61-5.64 s;
v15 full-bank table build 64536 B 5.68-5.70 s; v15 nxt5-style round f999 64562 B 5.68 s. Same compile time (+1 %).

## Verdict
Not "ready" by the bar (total must be positive): release-path total -0.008 % +- 0.012 (zero). No family below -0.05 %.
As a HARVEST base it is score-neutral by construction: all 20 pinned tests run bit-identical outputs (fbAG 8 kept),
only #13 + small tests take the release path (#13 +0.008 +- .010, small 0). What it buys: pinned beams finish 6-10 %
earlier (fewer 4.60 s width cuts / 110 MB flags), ~10 % less memory, 600 B smaller source (room for longer table rows),
and the option to draw slightly wider W or per-test fbAG (pair 3) in redraws.

## How to switch the harvest pipeline to v15
No harvest file needs editing. Replace the build command only:
- fine-tune round: `zsh claude-v8/v15/nxt5_v15.sh R` instead of `zsh claude-v8/harvest/nxt5.sh R`
  (same rnd5/ann5 draws, writes releases/harvest/fR.cpp and harvest/log/fR.json exactly like nxt5).
- table / any mk.py call: `python3 claude-v8/v15/mk15.py NAME 'comment' SPECS...` with the same SPECS as mk.py
  (e.g. `$(python3 claude-v8/harvest/tab.py)` for a T-table). Keep HV_MAX=65435 as nxt5 does (it is also mk15's default).
- rec.py / best.json / rnd*.py unchanged: banked rows reproduce exactly on v15.
- Optional per-test knob: append `:3:A` to a spec to run that test with fbAG = A (default 8 for table tests).
- Local debug build with HV_W/HV_PRINT hooks: `HV_REL=0 HV_OUT=/some/dir HV_NOLOG=1 python3 claude-v8/v15/mk15.py ...`
  (65076 B with the full bank, still under 65435).
- To revert: use harvest/nxt5.sh / mk.py again (nothing was changed there).
