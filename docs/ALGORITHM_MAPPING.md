# DAA Coursework Mapping and Algorithm Complexity

Code locations: `src/algorithms.cpp` (algorithms), `src/engine.cpp` (actual restaurant workflow), `src/mainwindow.cpp` (GUI/tests/benchmarks). All code implementations are C++17.

| Syllabus concept | Implemented API | Complexity | Restaurant relevance / usage |
| --- | --- | --- | --- |
| Merge Sort | `daa::mergeSort` | O(n log n) time, O(n) extra | Sort booking demand; benchmark |
| Quick Sort | `daa::quickSort` | Average O(n log n), worst O(n²); average O(log n) stack | Sorting and benchmarking |
| Iterative Binary Search | `daa::binarySearchIterative` | O(log n), O(1) extra | Indexed lookup demo |
| Recursive Binary Search | `daa::binarySearchRecursive` | O(log n) time and recursion | Indexed lookup demo |
| Maximum Subarray | `daa::maximumSubarray` | O(n log n), O(log n) stack | Longest profitable service segment |
| Fast Power | `daa::fastPower` | O(log exponent) | Binary modular exponentiation |
| Celebrity | `daa::findCelebrity` | O(n) time, O(1) extra | Recognized entity in directed graph |
| Strassen 2×2 block | `daa::strassen2x2` | 7 products vs 8; generalized recurrence O(n^2.807) | Matrix operation teaching sample |
| Activity Selection | `daa::activitySelection` | O(n log n) | Select maximum compatible bookings |
| Interval Partitioning | `daa::intervalPartitioning` | O(n log n) | Minimum concurrent resource count |
| Huffman Encoding | `daa::huffmanCodes` | O(n+k log k) | Compress repetitive event stream |
| Dijkstra | `daa::dijkstra` and `Engine::pathToTable` | O((V+E) log V) | **Live kitchen-to-table shortest route** |
| Prim | `daa::primMST` | O(E log V) | Low-cost infrastructure graph |
| Kruskal | `daa::kruskalMST` | O(E log E) | Low-cost infrastructure graph |
| 0/1 Knapsack | `daa::knapsack01` | O(nC) pseudo-polynomial | Kitchen resource selection |
| Matrix Chain Order | `daa::matrixChainOrder` | O(n³) | Calculation order |
| LCS | `daa::longestCommonSubsequence` | O(nm) | Compare logs/event sequences |
| Optimal BST (successful hits) | `daa::optimalBST` | O(n³) | Search keys weighted by frequency |
| Bellman-Ford | `daa::bellmanFord` | O(VE) | Graphs with negative edge weights |
| Floyd-Warshall | `daa::floydWarshall` | O(V³) | All-pairs routes |
| Held-Karp TSP | `daa::tspHeldKarp` | O(n²2^n) | Exact delivery tour, max 11 points |
| N-Queens | `daa::nQueens` | Exponential / O(n!) search bound | Constraint-based backtracking |
| Subset Sum | `daa::subsetSum` | O(2^n) worst case | Exact batch resource feasibility |
| FIFO / LIFO / best-bound B&B | `daa::branchAndBoundKnapsack` | Exponential worst-case | Compare exact search node policies |
| Ford-Fulkerson (Edmonds–Karp) | `daa::fordFulkerson` | O(VE²) | Capacity throughput |
| Max bipartite matching | `daa::bipartiteMatch` and `Engine::allocateTables` | O(VE) DFS augmentations | **Live group-to-table assignment** |
| Chinese Remainder Theorem | `daa::chineseRemainder` | k Extended Euclid operations | Modular cycle synchronization |
| Naive string search | `daa::naiveSearch` | O(nm) | Search menu / events |
| Rabin-Karp | `daa::rabinKarp` | Average O(n+m), worst O(nm) | Rolling hash matching |
| Finite automaton matcher | `daa::finiteAutomatonSearch` | O(256m²+n) in simple precomputation | DFA state transitions |
| KMP | `daa::kmpSearch` | O(n+m) | LPS-based substring matching |
| Master Theorem / recurrences | Lab reasoning worksheet | Theory only | Report asymptotic bounds |

**Scope transparency:** Live table assignment uses only matching or first-fit; the remaining syllabus algorithms execute in the separately demonstrated Algorithm Lab. Strassen is implemented as a correct 2×2 Strassen block rather than a recursive arbitrarily sized Strassen system. Optimal BST covers *successful search probabilities only*; an optimal BST with dummy/failure keys would require more data and states. A recurrence solver is not implemented: the Master Theorem page displays pre-derived examples. Huffman outputs prefix codes and bit counts, not an on-disk compressed file. Application metrics are from an educational simulator, and the benchmark memory column is a theoretical bound.

## Architecture

1. `restaurant::Reservation`: ID, guest name, party size, arrival, duration, VIP, status, assigned table, seated minute.
2. `restaurant::Table`: ID, seat capacity, floor coordinates, current reservation, maintenance state.
3. `restaurant::Order`: kitchen ticket, dish, prep time, remaining prep, priority, chef, status.
4. `restaurant::Engine`: owns state, deterministic scenarios and discrete-time transitions.
5. `MainWindow`: eight Qt UI pages; no algorithmic logic is duplicated in Qt code except benchmark harness/report formatting.

## Core allocation constraints

- A table may seat **at most one party** at a time.
- A party can be assigned only if `table.seats >= reservation.guests`.
- Out-of-service tables cannot be assigned.
- Guests are eligible to seat only after their arrival minute.
- VIP groups have precedence in the input ordering; the matching routine maximizes the **number** of seated groups, not their weighted VIP satisfaction.
- Matching attempts smaller feasible tables first but a maximum-cardinality matching **does not guarantee global minimum empty seats**. Be careful not to claim a mathematical optimal seat-waste result.
- Reservations end after their actual `seatedMinute + duration`, freeing tables for waiting parties.

## Kitchen scheduling

- One ticket is automatically created when a party is seated.
- Three fixed chef slots are available. Service is non-preemptive.
- At each time tick, cooking tickets advance one simulated minute; completed tickets transition to `Ready`, then `Served` after two minutes.
- Idle chefs dispatch the next ticket using FIFO, shortest remaining prep, or highest priority (FIFO tie break).
- A kitchen policy does not change reservation seating decisions in the current simulation; results in kitchen-served counts can change while seating/wait measures tie.

## Complexity report tips

- **Asymptotic:** Big-O describes growth rate, independent of particular laptop timing.
- **Empirical:** Qt `QElapsedTimer` provides wall-clock timings on deterministic inputs (seconds converted to milliseconds). Execute multiple trials if you need statistical confidence.
- **Memory:** Report the Big-O auxiliary memory bound as a theoretical model, not a measured RAM footprint.
- **Correctness:** For sort benchmarks compare against `std::sort`; for string matching compare results against naive baseline; for binary search ensure returned index matches target.
- **Stress:** three deterministic workloads: normal, clustered rush, and some out-of-service tables.
- **Adversarial examples:** duplicate keys for sorting, highly repetitive strings for KMP / naive, impossible-to-seat oversized groups.

## Test strategy

`tests/test_core.cpp` includes randomized integer sorting and searching, exact output tests for D&C/greedy/DP/graphs/flow/matching/string methods, core reservation invariants, scenario completion, 18 case comparisons, and route checks. Use `RUN_CORE_TESTS.sh` to run without Qt on any C++17 system.
