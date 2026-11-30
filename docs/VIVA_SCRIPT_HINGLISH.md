# DAA Project 49 — Hinglish Demo / Viva Script (4–6 minutes)

**Intro (30 sec):**
"Good morning sir/ma'am. Hamara project RestaurantFlow hai — Restaurant Reservation, Table and Kitchen Workflow Optimizer. Ye poora core C++17 mein implemented hai, aur desktop interface Qt Widgets se banaya gaya hai. Main idea hai reservations, table capacity aur kitchen preparation ko algorithms ke through manage karna, phir different strategies compare karna."

**Overview (40 sec):**
"Dashboard mein real-time indicators hain: seated guests, occupancy percentage, average waiting time aur kitchen tickets. Hum simulation ko minute-by-minute run kar sakte hain. Normal, Peak Hour Rush aur Capacity Shortage — teen workload scenarios hain. Main 20 simulated minutes advance karta hoon aur state changes show karta hoon."

**Reservation (60 sec):**
"Har reservation ke paas unique ID, guest count, arrival time, dining duration aur VIP flag hai. Table allocation ki constraint hai: table capacity party size se kam nahin honi chahiye, aur ek time pe ek table pe ek hi group. First Fit Greedy baseline first suitable table choose karta hai. Optimized alternative maximum bipartite matching hai jisme left side reservations, right side available tables aur edge tabhi banti hai jab capacity fit hoti hai. Augmenting paths use karke maximum number of groups seat karte hain. Ye algorithm globally minimum unused seating guarantee nahi karta."

**Floor / Dijkstra (45 sec):**
"Ab main floor map par Table 9 click kar raha hoon. Kitchen, aisles aur tables ko weighted graph model kiya hai. Dijkstra minimum distance route calculate karta hai using min-priority queue. Nonnegative edge weights pe complexity approximately O((V+E)logV) hai."

**Kitchen (45 sec):**
"Kitchen mein three chefs parallel work karte hain. FIFO mein orders arrival order mein, SJF mein shorter jobs pehle, aur Priority mein higher-priority tickets pehle dispatch hote hain. Job once start ho jaye, non-preemptive run karta hai. Main algorithm switch karke next 10 minutes ka ticket state show karunga."

**Algorithm Lab (50 sec):**
"Project syllabus bahut broad hai, isliye restaurant simulator ke saath reusable C++ algorithm lab bhi hai. Sorting: merge/quick. Searching: iterative and recursive binary search. Divide and conquer: maximum subarray, fast power, celebrity and Strassen. Greedy: activities, intervals, Huffman, Prim, Kruskal, Dijkstra. DP: knapsack, LCS, matrix chain, optimal BST, Bellman-Ford, Floyd-Warshall, Held-Karp TSP. Backtracking: N-Queens/subset sum. Branch and bound, Ford-Fulkerson, bipartite matching, CRT, and string matching including KMP and Rabin-Karp. Har demo actual function execute karta hai, with expected complexity."

**Benchmark & comparison (50 sec):**
"Benchmark page pe same deterministic data par algorithms ko run karke QElapsedTimer se wall-clock runtime compare karte hain. Correctness PASS indicator bhi hai. Memory column theoretical auxiliary complexity batata hai, actual memory profiling nahin. Scenario Report mein teen scenarios, do seating policies aur three kitchen policies ka 18-run experiment execute hota hai. Waiting time, completed parties, served tickets, utilization show hota hai. Results kabhi tie bhi kar sakte hain because every strategy every workload pe better nahin hoti."

**Closing (20 sec):**
"Is project se humein theory ko practical system mein integrate karna samajh aaya. Core takeaways hain: constraints ko graph problem mein model karna, scheduling policies compare karna, exact vs approximate approaches ko distinguish karna, and empirical complexity/algorithm validation. Thank you."

## Teacher ke common questions

**Q1. Ismein DAA kaha apply hui?**
Actual engine: bipartite matching for tables, first-fit baseline, Dijkstra for service routes, FIFO/SJF/priority scheduling. Additional syllabus algorithms live C++ Algorithm Lab mein run hote hain.

**Q2. Kya ismein Python/web hai?**
Nahin. Logic C++17 mein hai; Qt Widgets sirf C++ GUI framework hai.

**Q3. Matching ki complexity?**
DFS augmenting path approach approx O(VE), V = number of waiting reservations and E = feasible guest-to-table edges. Implementation ka max-cardinality objective count maximize karta hai, not overall seat-waste minimum.

**Q4. Dijkstra mein negative weights allowed?**
Nahin. Agar negative weights hain to Bellman-Ford consider karte hain; negative cycles unreachable path metric ko invalidate karte hain.

**Q5. SJF always best hota hai?**
No. SJF typical waiting-time improvement kar sakta hai but long jobs starve kar sakta hai. Priority also starvation introduce kar sakta hai. FIFO simpler and fairer by arrival time.

**Q6. Qt GUI `.exe` kaise banta hai?**
Qt Creator mein CMakeLists.txt open, desktop Qt kit select, Release Build. Uske baad windeployqt Qt runtime files copy karta hai. BUILD_WINDOWS.bat included.

**Q7. 0/1 Knapsack vs fractional?**
0/1 item either full choose hota hai ya exclude; DP O(nC). Fractional knapsack mein partial unit allowed; greedy ratio sorting suitable hota hai, but 0/1 mein greedy optimal guarantee nahi deta.
