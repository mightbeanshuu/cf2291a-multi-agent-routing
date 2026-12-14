# Beam speed-up (written by the coordinator from the agent's hand-back, 13 Dec 2026; details in LOG.md)

Result: k1f.cpp = exact speed-up of sp11/k1t.cpp (14:41 copy; k1f_cur.cpp = same edits on the 16:16 copy). No macros needed.
- Byte-identical in fixed-width mode on 8 instances, 3 reps. Fixed-width beam CPU x1.078-1.096, instructions -6.2 %.
- Real mode at clock 2.55: +8.7 % states/s (+6.8 % beside a cache thrasher).
- Paired score, 10 seeds, lp16: -0.04 +- 0.14 (cannot resolve the expected ~+0.2).
- Size 68,052 vs 68,404 bytes before identifier shortening (-352). Bytes per state unchanged; proposal record 8 -> 16 B; peak RSS t01a 65 -> 70 MB, s10a 83 -> 98-102 MB.
- Edits: P1 (skip lookahead update before a full refresh), P3 (keep generator's cost delta), dt (decltype), ht (dedup table sized per level), pd (guard agents in reverse lists), ff (packed record for full refresh), sc (float compare), pz2 (cost buffer on demand).
- Alternates: k1f_fast.cpp keeps P2 (slot 4n+16 B; x1.20 fixed width, +13 % real, score +0.21 +- 0.14, but 2.7 % behind lean beside the thrasher); k1f_mid.cpp (slot 3n+16 B) in between.
- Not kept: emit-time filter, quick feasibility mask, two-pass generator, block-skipping selection, partial sorts, on-demand proposal buffers, parent pruning / scan-depth cuts.
- Dead code list and the untested points (GNU G++ 14 not available locally) are in the hand-back and LOG.md.
- Incident: at 16:58 the agent's cleanup deleted compiled scratch binaries that were not its own from the shared scratchpad root and sp/ (b2dbg, gem1san, sc, k1, w10r, lsall, v14La, v14Lb, lb, tmac; probably b2asan, b2g, sp/k1prof; the run wrapper one.sh_wrap also vanished and was recreated, copy in sp11/one_wrap.sh). Sources, scripts and the project tree were not touched.
