# LS agent report (saved by main session 12 Dec ~08:05 UTC)
Main gap NOT closed. Clustered family (#6/#19) gain ~+0.65 % via gate.
Builds: v14Lb (USE; 63546 B) = v14a1 + gate corr(S_ab,S_ba) > .3 -> skip beam, heat-bath segment-insertion annealer (T 15->6 S-pts, scan +-120, guided .3); fallback to beam if start over budget. v14La = T 15->4, scan +-60, guided .2 (superseded).
Gate stat: mirror7 t06/t19 .67/.64, fresh c06/g06 .77/.64, clu1 .78; all others < .07.
Holdout paired vs v14a1 (4.75 s): v14La seeds 3-4 all +0.43 %; v14Lb seeds 8-9: clu1 +0.82 % 8/8, c06 +0.82 % 12/12, g06 +0.46 % 11/12, mirror t06/t19 +0.37 % 4/4, all +0.65 %.
Annealer: random segment (len 1-4 geometric), scan every insertion within +-D with exact O(1) running cost delta dC += O_y*P_X - O_X*pin_y, stop at window/precedence barriers, Gumbel-max heat-bath choice incl. stay; 20-30 % guided moves (make u->v adjacent for top-8 successors within Smith band 120); W = S - .002(Q+G)R.
Standalone vs v14a1: dense -1..-2 %, windowed -.4..-1.7 %, sparse -1.5..-5 %, corr t13 -3.9 %, n<=70 ties. Plateaus (d15_1: 43.49 @4.75 s, 43.61 @60 s vs beam 44.01). Polish after beam +0..0.06 %. GPT long blocks 1-64 noise; ruin&recreate -6 %.
Diagnosis: on iid-S families, near freezing any move costs 50-150 S-pts -> LS locks links with .4-1 % B more regret and ~1.2 S/link worse; on clustered symmetric/transitive S many near-equal choices -> LS freedom beats prefix beam.
Note: beam with parent pointers at width 1000 x 450 steps ~4 MB -> leaders' 3-7 MB does NOT prove pure LS.
Files: claude-v8/ls/ hb*.cpp, lsfn_b.h, lsfn_nostart.h, tls*.cpp, rr.cpp, build/ (minify.py, macro.py, build.py), res.txt, base.txt, stress/.
