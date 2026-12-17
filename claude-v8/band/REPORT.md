# band (18 Dec, agent report saved by main session) — boundary-band tie-break: NOT shippable; hr1 stays base
H forced-back levels (18 copies): base 498, null 510, W x1.25 619, W x2 393, 2-step key 480, greedy 4-step rollout 382, parent diversity 396, last-agent diversity 462-464, risk 494 (very noisy metric).
Equal width (17 dense, null +0.027 se .017): rollout4 +0.066 (.020, 13/17) at x2.79 CPU; tiny-beam rollout +0.075 at x4.07; 2-step key +0.024 at x1.53; plain width x1.5 +0.062 (.017, 14/17) at x1.5 -> width is 2-3x more CPU-efficient. Cheap variants -0.030..+0.029.
Equal time SECS 1.85: dense rollout4 -0.103 (0/10), 2-step -0.038, diversity -0.01..-0.04, risk +0.043 then -0.033. Sparse rollout4 -0.52/-0.30.
Only lead: last-agent diversity on spIid (BE=3): release vs hr1 8x4x12 = +0.041 % (se .026, 7/12), sign not stable, weight curve noisy, mirror7 t10/t23 -0.02. Below bar.
Reference only (not recommended): band/rel_short.cpp 63,832 B, sparse-gated, dense identical to hr1 at pinned width. Notes: NOTES.txt.
Verdict: remaining headroom is breadth/speed, not ranking at the cut (agrees with construct/).
