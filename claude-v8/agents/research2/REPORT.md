# Web research, 11 Dec ~19:50 IST (subagent report, condensed)

## Public discussion of contest 2291
- Nothing substantive is public. Announcement thread https://codeforces.com/blog/entry/159049 (60 comments) is logistics only.
- Verified there / in the statement: randomisation allowed, no repeat-run requirement; generator not published;
  each preliminary test has 4 FINAL siblings: same N and generator family, fresh seeds -> per-family tuning transfers, per-seed tuning does not.
- Standings at fetch time: rank 1 = 914.36, rank 20 = 911.92, 3377 ranked. Top 20 within 0.27 % -> looks like a near-ceiling plateau,
  so our 0.8 % gap is probably concentrated in a few families (inference, not verified).
- A leaked SA-based solver is on ideone (BlTiGB); not used, not submitted (rules require original work).

## Past Huawei write-ups (none on permutation + beam)
- Psyho: choose parameters per instance type; two-phase SA with surrogate objective. icecuber 2022: random tie-break epsilons (results unstable).
- Degalat57 2023: run all strategies, keep best per test. Rafbill / AtCoder: Euler-tour beam (do/undo, no state copies), hash dedupe, many small beams keyed by a feature.

## Literature
- Min latency / TD-TSP: GILS-RVND (O(1) concatenation evaluation), MDM-GILS-RVND (pattern mining from elites), Balas-Simonetti DP (exact over bounded displacement k).
- Single machine with setups: ILS-RVND, block move with incremental evaluation, iterated dynasearch.
- SOP: SOP-3-exchange, EACS, LKH-3; Libralesso et al. 2020 iterative beam search with prefix-equivalence pruning (what we already do).

## Ideas ranked by the agent (status against our own results)
1. exact window re-optimisation (Held-Karp 10-12 / Balas-Simonetti)   -> already in the solver; gains ~0 on beam orders
2. prefix-equivalence dedupe + stratification                         -> dedupe present; one-per-bucket stratification tested negative
3. portfolio of guide settings by family; lookahead weight decaying with depth -> portfolio negative on sparse; DEPTH-DECAY NOT TESTED
4. backward / bidirectional beam                                      -> negative
5. second pass biased to elite edges / contraction of shared edges    -> NOT TESTED
6. rollout ranking at a few depths                                    -> NOT TESTED
7. Euler-tour beam                                                    -> states are already light; width x2.5 is worth only ~+0.15 % (see FINDINGS)
