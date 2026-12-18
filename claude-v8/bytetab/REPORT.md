# bytetab (18 Dec, agent report saved by main session) — byte-table placed-bit walk: exact but x1.011 dense vs v7; NOT shipped
bt1 = v7 + 8-bit long long tables (256 KB, built once per fastBeam), bt2 = nibble tables (32 KB). Identity 75/75 + FIXW6000 8 copies.
Walk is ~7% of gen, ~3% of beam: f18 27.1M bit iters -> 10.6M byte iters but 14 instr/byte vs ~10/bit. Gen instr bt1 vs v7 -0.1..-1%.
Cycles vs v7: bt1 dense x1.011 (t03 x1.021), bt2 x1.005; window path (t15, s10a) untouched x1.00. bt1 vs base ~x1.028.
Below the x1.05 gate: no release, no predictor run. Notes: NOTES.txt.
