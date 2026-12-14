# speed round 2 (saved by main session 12 Dec) — NEGATIVE, no release
Base = v14SC beam, fixed width 3000, mirror7, paired.
Profile: fbGen ~41 %, lookahead fbFull/fbUpd ~21 %, survivor loop ~16 % (history-store samples are misattribution), select/dedup ~14 %.
s1 one precomputed value per state: 1.025x, output changed on 7/24 (float order). h1 deferred ha writes 1.013x identical. h2 +hp buffer 1.010x identical.
st1: surviving children spread evenly in each parent's list -> lazy generation saves nothing. pr1: 40-49 % of parents have no survivor but oracle bound skips only 0-1.3 %.
Verdict: stop speed work; remaining <=2.5 % -> <0.03 official pts. Files: RESULTS.txt, base/s1/h1/h2/st1/pr1.cpp.
