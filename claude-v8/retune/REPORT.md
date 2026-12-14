# retune at judge-equivalent compute (saved by main session 12 Dec) — NEGATIVE, no release
Judge emulation: limit 4.75, elapsed() x per-test measured judge/local ratio. ROUTE_SECONDS=1.85 vs clock-scaled differ only -0.035 % total.
55 knob settings, paired, >=2 seeds: ordinary beam all within +-0.1 % (rounds, round split, FBHT, FBHG1, FBAG, FBHB, HM, ASR, tail, FINB, finishing width, combo);
best single FBSECORD 4.5 +0.025 % mirror7 -> holdout (46 inst, 92 pairs) -0.002 %. Sparse defaults a sharp optimum (SPHB/SPHT/SPAG off-default lose up to -0.58 %).
Clustered: first-pass hits (macro .2 +0.15 %, seg 6 +0.11 %) did not replicate on seeds 3-6 (pooled ~+0.02). corrFam FINSEC 4.0 +0.03 % (~+0.01 pt).
=> v14SC parameters already optimal at judge compute. Tools: claude-v8/retune/mkrel.py, mkexp.py, pair.py, gen.sh -> inst/ (fresh holdout), LOG.md.
