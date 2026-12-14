# fspec — family-specialised beam (12 Dec 2026)
Base = compact/c5.cpp (v14K1 beam) + ROUTE_CLOCK knob (elapsed() x CLK); mk.py builds variants (DEV=1 -> env knobs ROUTE_*), mkb.sh NAME -> bin/NAME (+FBW diag), bin/NAME_fx (FIXW);
mkp.sh -> per-phase profile (treediff/prof.py). pair.py/q.sh: paired concurrent runs, MODE u255 (limit 4.75, CLK 2.55), st.py summary (delta = B vs A).
Sets: SP = mirror t10 t23 + fam/inst s10_* s23_* (18 inst); PR = mirror prec + retune/inst m*; WN = mirror windowed + win/inst w*.

## Profile at FIXW 3000 (local, ns per state; machine shared with another agent)
| test | auc+full | gen | sel | child | scan/state | emitted/state | cost-loop iters/kid |
| t10 sparse | 160 | 290 | 116 | 233 | 144 | 118 | 44 |
| t18 prec | 50 | 181 | 71 | 223 | 125 | 11.4 | 11 |
| t17 win | 56 | 176 | 86 | 210 | 86 | 47 | 29 |
| t03 win | 57 | 193 | 79 | 205 | 89 | 35 | 20 |
Sparse: auction+fbFull every 8 layers ~20 %; gen emits ~118 candidates/state (no pruning: all background links pass).
Precedence: 91 % of scanned candidates rejected by the pred check (found 11 of 125).
Windowed: ~50 % rejected by window masks (already a mask path).

## Sparse
- GS=30 strong-link candidate mask (last's S>=30 out-neighbours | first 8 raw ranks; restricted states unmasked): beam width 2170 -> 2510 at judge budget (1.16x only: F&8 path walks placed bits).
  SP 36 pairs: -0.032 % (se .069). With D2S 280: +0.080 % (se .077), 22/36.
- PB=1 (coordinator lead: decreasing width profile exp(-k/n) under the time controller): SP 36 pairs +0.015 % (se .082) -> flat.
- PB=2: SP 36 pairs -0.166 % (se .056), 13/36 -> dead. The fixed-width t10 +0.4 % was single-beam chaos.
- GS30+D2S280 seeds 3,4: +0.055 % (se .092); pooled 72 pairs above -> ~+0.07 %, below bar (as v14fa +0.105 on v14a1).

## Precedence
- PE=1 ready mask ok[8] in St (successor update on child build, gen walks ok & window, no pred checks): hashes identical to base (FIXW 3000 t18/t05/t12).
  Speed FIXW 3000: t18 1.07x, t05 1.04x, t12 1.05x (gen -30..40 %, child +8..16 % from successor checks and 64 B larger St).
  PR 36 pairs: -0.002 % (se .007) -> flat (as expected from 1.05x).

## Compute sensitivity at the judge budget (base CLK 2.55 vs 1.275 = 2x compute, seeds 1,2)
- SP (18 inst): +0.291 % (se .072), 29/36 wins
- PR (18 inst): +0.094 % (se .022), 25/36 wins, 0 losses
- WN (30 inst): +0.119 % (se .018), 46/60 wins
=> On precedence and windowed even a free 2x beam speedup stays below the +0.15 % kill bar (and needs ~2x for the +0.1 % release bar).
   Only sparse can pay: +0.15 % needs ~1.45x, +0.1 % ~1.27x effective width.

## Sparse gen path check
- GP=1 (masked states via the sequential path, fm = FM & mask): identical hashes to the F&8 path, gen +30 % slower -> F&8 kept.
- GS30 D2S280 at FIXW 3000 t10: base total 1.117 s vs 1.035 s (1.08x); masked gen still ~250 ns/state for ~26-30 candidates
  (walks placed bits inside the 280-rank window). No cheap exact alternative found (byte tables ~ same cost).

## Verdict (kill rule)
Sparse best: GS30+D2S280 +0.067 % (se .072, 72 pairs) < bar. Precedence ready mask: 1.05x, flat. Windowed: masks already in gen
(found/scan ~45 %), no dominant family-specific waste; 2x compute is only +0.12 % -> no change can reach the bar. No release, no probe.
Coordinator lead PB (decreasing width profile): PB 1 +0.015 % (se .082), PB 2 -0.166 % (se .056) on SP -> dead at judge budget.
Kept: mk.py (all patches as knobs; DEV=1 -> env), src/dev4.cpp + bin/dev4 (all knobs: GS GF D2S PB PE GP), bin/base, res/*.txt.
