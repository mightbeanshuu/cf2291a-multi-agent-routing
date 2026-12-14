# Round-6 experiment queue (deduped GPT + Gemini), 12 Dec. Status: TODO / RUNNING / DEAD(prior) / DONE
- G  cycle cover / assignment-guided construction (GPT4)            RUNNING (claude-v8/asgn agent)
- -- insertion start (user idea)                                     RUNNING (claude-v8/ins agent)
- D  iterated Balas-Simonetti / window DP from v14 (GPT2, Gem1)       DEAD(prior): BS k 6-12 zero on beam orders; iterated window DP from Smith -6..-10 %
- -- risk-adjusted candidate lists S - .002(Q+G) R (GPT)              DONE: already in v14s4 (S/(Q+G) - .002R)
Battery 1 (polish neighbourhoods from v14 outputs, one agent):
- A  ejection chains / sequential directed k-opt, exact segment cost (GPT3, Gem2)   TODO
- B  scattered-hole exact bitmask DP targeted by unrealised links + Sidney midpoint (GPT5, Gem3)  TODO
- C  alternating independent-position Hungarian assignment (GPT1)  TODO
- J  exact BnB on 22-35-node subproblems (Gem7)                     TODO
Battery 2 (new basins, one agent):
- E  EAX AB-cycle recombination of diverse strong orders (Gem4)      TODO
- F  Lagrangian layered-DAG Viterbi V[k][i] as beam lookahead (Gem5) TODO
- H  regret-priority Sidney contraction construction (Gem6, GPT6)    TODO
- I  fractional permutation / Sinkhorn + rounding (GPT7)             TODO
- K  clustered diagnostic: boundary vs internal vs regret loss (GPT) TODO

## Validation protocol (user, 12 Dec): every idea is built as releases/<name>/submission.cpp = v14s4 + method and submitted officially, 2 runs each
(judge noise sd ~0.40 on the total, 2-run mean sd ~0.28; baseline v14s3/v14s4 4-run mean 906.86). Rate limit 2 subs / 600 s.
A variant is "crossed off" when its 2-run mean is not above 906.86 + 0.4. Promising ones get 2 more runs.
AFTER TESTING: the LAST positive submission is system-tested -> resubmit the champion (currently releases/v14s4) at the end.
Added from Gemini sections 2-4:
- L  Thompson-Orlin cyclic-transfer positive-cycle search on position potentials (Gem2B)   TODO (battery 1)
- M  CMSA: union graph of diverse solutions (incl. BACKWARD suffix beam) + sparse BS-DP k 16-20 (Gem4 crazy)  TODO (battery 2)
- N  clustered: cluster extraction + per-cluster exact DP with 1-3 sub-chains (Gem3)        TODO (battery 2)
- O  sparse: forced-link degree-1 pre-contraction; widen band 2.5x on sparse                  TODO (battery 2; band widening partly tested before)

## Status update 12 Dec ~06:00 UTC
- G assignment-guided: DONE locally (noise / -2..-4 %); builds v14a1, v14a2 -> official 2x each.
- Insertion start: rebuilt v14i1 (Windows IN-macro CE fixed) -> official 2x.
- A ejection chains + C Hungarian + subset DP (GPT exact code gpt1.cpp): DEAD — 5 accepted moves / 74 runs, output == input.
- A k-opt + B scattered-hole DP (Gemini exact code gem1.cpp, crash fixed): DEAD — 19 accepted / 74 runs, +0.002 %.
- E, F, H, I, M, N: Battery-2 agent (claude-v8/bat2/) building v14b2<letter> releases.
