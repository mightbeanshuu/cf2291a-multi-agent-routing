# Gemini round 10 (12 Dec ~09:05 UTC)
Why LS wins on clustered-symmetric: S is ~transitive inside clusters, so random segment cuts often heal well; and a whole cluster moves as one super-agent paying only the average-ratio cost P(B)O(M)-O(B)P(M). S+S^T symmetrize then orient loses 20-30 % of G -> no.
Exact deltas: Or-opt dC = P(B)O(M) - O(B)P(M); k-segment permutation dC in O(k) from segment sums; reversal via prefix F[t]=sum pin*PO[r-1], R[t]=sum O*PP[r-1].
TOP 3:
1. Candidate-guided asymmetric sequential k-opt (LK-style, k=3..8, top-25 candidates by alpha*S-.002R-gamma*c_mid), orientation-preserving, exact O(k) cost; soft-window ILS. Kill: polisher on champion outputs, k>=5 must give >= +0.15 %.
2. CHAIN-SMITH SA in linear-forest space: state = set of directed chains, permutation = chains sorted by composite rho = O(B)/P(B) (Kahn-rho for DAG). Moves: relink (add u->v, split u's old tail and v's old head, merge), split. Only a 1-edge barrier; a pair linked moves both halfway (half the inversion cost). Kill: m=0 prototype, 5 s on dense + sparse + clustered vs beam.
3. AP (LAPJV) cycle cover on cost-augmented W, break worst backward edge per cycle, sort chains by rho, exact-cost patching, Lagrangian edge penalties over 40 iterations; polish with #1.
