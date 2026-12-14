# Forced future token cost

Smith ordering minimizes the pairwise order cost without constraints. For two agents a,b with O[a]/pin[a] > O[b]/pin[b], putting a before b costs an extra D(a,b)=O[a]*pin[b]-O[b]*pin[a] >= 0.

Build the transitive closure of the DAG together with window-implied orders: r[a] < l[b] forces a before b. Sum D(a,b) over these forced inversions and assign each term to its required earlier endpoint a. In a feasible prefix, b cannot have been placed while a remains unplaced. Consequently, the sum assigned to remaining agents is a lower bound on future inversion cost.

Adding the sum assigned to placed agents to the beam ranking is equivalent, up to a constant, to subtracting this remaining-cost bound. Complete orders all receive the same constant. Actual token cost, budget acceptance, and the final nonlinear objective are unchanged.

verify_forced_cost.py exhaustively verified the bound on 32 independently generated seven-agent instances: 1,362 feasible orders, 9,534 prefix states. It also verified that the closure-based adjacency filter never rejects a consecutive pair in any feasible order.

Full-budget pilot: only +0.174289 across 16 pairs, 5 wins / 3 ties / 8 losses. This result is too inconsistent to promote. The mathematical validity of a heuristic does not establish a score benefit.
