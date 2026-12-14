# Gemini round 4 (11 Dec ~20:30), condensed
- A1 (very high): prefix-beam horizon lock-in; all states share an ancestor 15-25 steps back, decisions older than that are frozen on a 1-step heuristic.
  Proposes a 2-edge-guided, regret-aware candidate-list SA as the main solver (we HAVE this as claude-v8/cs.cpp: 1 % below the beam, and a 60 s cold run
  of it still ends below the 4.7 s beam: a15 44.09 vs 44.2, a05 29.60 vs 30.2).
- A2: 12-entry lookahead lists deplete / are regret-blind / contain infeasible edges. A3: thin feasible sets on windowed tests. A4: first-128 window
  (KILLED by measurement, see FINDINGS). A5: linearisation is fine.
- B: regret exponent p = 2 (Regret/B = 3*T*(sigma/n)^2, checks against our numbers: predicted .0208, measured .021); optimum has regret = link loss / 4;
  we are at .18 instead of .25, but the minimum is flat: moving there is worth only +0.11 %. "Under-spending regret is NOT the gap."
  (Our own test: cost multiplier 0.7-1.2 is flat.)
- C (sparse): LAP with regret-weighted costs -> cycles -> cut into chains -> order chains by block Smith ratio -> guided SA with full strong-neighbour lists.
- D: single bet = guided SA above the beam.
