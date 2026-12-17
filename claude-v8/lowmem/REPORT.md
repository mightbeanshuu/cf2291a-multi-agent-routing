# lowmem (18 Dec, agent report saved by main session)
Base m7g_hr.cpp (= hr1). Beam memory cut 40-52% (pinned W6000 peak MB, base->lowmem: t01 44.7->26.7, t03 54.3->28.4, t11 41.2->26.0, t15 57.3->33.9, t17 51.3->29.7, t21 35.3->17.1, s10a 65.9->38.4, t10_e1 69.3->41.7).
Changes: hp/ha path arrays -> parent-pointer pool (4 B/node, GC every 32 levels, id in state padding, state stays 168 B); lookahead rows lazily allocated; proposal arrays reserve-only; hash table grows per level; proposal cost 32-bit (12 B vs 16; exact recompute on overflow: 11% sparse, 0.7% dense children); selection filter in 4096-entry stack block.
Identity: all 75 local copies byte-identical beam hashes at W1500 and W6000 (170 hashes each); shortened release preprocesses to same tokens.
Speed at equal width (W6000): dense x0.99-1.006, sparse x0.96-0.97, geo x0.988. With 2 bandwidth hogs: t03 x1.015, t15 x1.007, s10a x0.978 (weak evidence).
Equal-time ab.py 1.85 s: dense 12 reps +0.016% (se .003, 4/4, loaded machine); sparse 8 reps -0.050% (se .059, 3/12). Earlier quiet: dense +0.002% (.004), sparse -0.020% (.045).
Release: claude-v8/lowmem/lowmem_release.cpp 64,241 B (ren.py renames 50 long locals, -2,182 B). No pragma. Leaders' 3-20 MB not reachable with identical decisions.
Not judge-tested. Notes: NOTES.txt.
