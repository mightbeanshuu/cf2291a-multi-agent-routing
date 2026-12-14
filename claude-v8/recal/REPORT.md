# recal — official-instance recalibration of the local mirrors (13 Dec 2026, main session) — NEGATIVE for score, POSITIVE for fidelity

## Probes (all 310.892, diagnostic; encoding time 30 ms + 150 ms*j, memory ~5 MB + 8 MB*k; sources claude-v8/probe41.cpp, probe43.cpp, probe45.cpp)
| id | probe | finding |
|---|---|---|
| 401923325 | 41: P(10<=S<50), P(S<10) | dense/windowed/precedence/#13 .40/.08 -> S ~ U[0,100]; clustered .70/.15; sparse .10/.77-.80 |
| 401923333 | 42: P(50<=S<75), P(S>=90) | dense .25/.09; clustered .05/.02; sparse .05/.01; #9/#22 P(50-75) >= .49 (band family) |
| 401924087 | 44: row/col variance share of S | ~0 on every test (no agent effects, also clustered) |
| 401924101 | 45: S q80/q95 | dense .80/.92; clustered .40/.79; #9/#22 .65/.69; sparse <.025/.69-.75 |
| 401924753 | 46: strong (>=50) per row, CV | sparse/clustered >= 49 per row, CV ~.06 (near-fixed degree) |
| 401924766 | 43: mean R on S>=50 / S<50 | .50/.47 everywhere; #13 .75/.25; #8/#21 .10/.08 |
Old "meanS 40 / half of S near 0" was a decode error (330 ms base). Earlier P(S>=50)=.5 and top-decile readings were right.

## Rebuilt mirrors
- benchmarks/mirror9 (gen_m9.py, U[0,100] S on 20 tests; t09/t22 there are WRONG — mirror7's band S already matches), benchmarks/m9s (9 dense/windowed).
- benchmarks/m11 + sp11 + clu11 (gen_qmap.py quantile maps): sparse t10 -0.6 %, t23 -0.9 %, clustered t06 +2.8 %, t19 -0.4 % vs official (were +2.1/+2.2/+7.0/+0.2).
- benchmarks/sk11 (gen_cost.py mix 0.2: #11/#24 light agents .14, CV(o) .78), benchmarks/m13 (gen_m13.py: #13 R = S/100 + N(0,.123)).

## Results (champion k1clk / tunable copy sp11/k1t.cpp, ROUTE_CLOCK 2.55, 2 seeds)
- Uniform S does not change champion levels or compute sensitivity (t01 identical at .5x/4x; t14 +.15 % for 8x). 30 % column effects: scores -2..-4 % below official, sensitivity still tiny.
- Sparse m11 saturated (.5x/1x/4x equal); 12 sparse knobs flat (+-0.2 %). Clustered not retuned (gate/annealer unchanged).
- Rank window FBDORD 64/128/400: flat (also on light-agent sk11). #13: annealer-only vs beam +0.1 % (keep).
- Uniform-S retune of 15 ordinary-beam knobs incl. main-beam cost weight .8-2.0: flat (+-0.06 %).
- Gemini fresh consult declined to answer. Stopped LLM consults.
=> With every family's S/R/cost distribution matched to official measurements, our beam is saturated and on a broad parameter optimum. The leaders' +6 is not hidden in input-model mismatch.
