# RestaurantFlow — Restaurant Reservation, Table & Kitchen Workflow Optimizer

**DAA Project 49 | 100% C++17 logic + Qt Widgets GUI | Windows Desktop**

![Type](https://img.shields.io/badge/Language-C%2B%2B17-blue)  ![UI](https://img.shields.io/badge/GUI-Qt_Widgets-green)

This repository provides a functional restaurant operations simulator and an algorithm laboratory. Its algorithms are implemented in pure C++17 (no Python, browser, server, JavaScript, or external database). The GUI uses Qt Widgets.

## What the application does

- **Operations dashboard**: arrivals, seated guests, seat utilization, mean wait, kitchen queue, served tickets, estimated ticket revenue, and activity feed.
- **Table reservations**: add / cancel bookings, VIP precedence, first-fit vs maximum bipartite matching, seat/capacity constraints.
- **Interactive restaurant floor plan**: click tables, inspect capacity/occupancy, kitchen-to-table shortest routes using Dijkstra on a weighted service graph.
- **Kitchen workflow**: three chefs, automatic food tickets on seating, custom tickets, FIFO / Shortest Job First / Priority Queue, minute-by-minute preparation state.
- **Algorithm laboratory**: 34 selectable implementations/demonstrations from the assignment. Sample and user-input tasks, results, time and auxiliary-space complexity.
- **Benchmark laboratory**: compare sorting/searching/string-matching time with deterministic data and correctness checks. Memory column reports theoretical extra-space complexity, not a measured heap profile.
- **Scenario report**: 3 scenarios (normal, rush, constrained capacity) × 2 seating policies × 3 kitchen policies = 18 reproducible simulations, CSV export.
- **Persistence**: export/import bookings as CSV; save and reopen complete state as JSON.
- **Tests**: standalone headless C++ test suite (does not depend on Qt).

## Requirements

| Component | Version / note |
| --- | --- |
| Windows | Windows 10/11 (64 bit) |
| Qt | Qt 6.x Widgets kit, or compatible Qt 5.15 kit |
| IDE | Qt Creator (recommended) |
| Compiler | MinGW or MSVC **matching your installed Qt kit** |
| CMake | 3.16+ |
| C++ standard | C++17 |

> **Important**: A compiled Windows `.exe` is *not bundled* in the source ZIP. The Windows application must be built with an installed Qt + C++ toolchain. The included `BUILD_WINDOWS.bat` builds and deploys an `.exe` once these requirements are installed. The core algorithms have been compiled and their tests run on Linux; the Qt GUI could not be compiled in the provided environment because Qt development files were unavailable.

## Easiest way to run it (Windows, Qt Creator)

1. Install Qt Online Installer from Qt's official website. Select **Qt 6 Widgets for Desktop** with either a MinGW 64-bit or MSVC 64-bit kit, Qt Creator and CMake. Keep the compiler consistent with the kit.
2. Unzip this project into a folder such as `C:\Projects\RestaurantFlow_CPP`.
3. Start **Qt Creator → File → Open File or Project** and select `CMakeLists.txt`.
4. Select your **Desktop Qt 6 (64-bit)** kit, then **Configure Project**.
5. Choose **Release** if you want the `.exe`; click **Build** (hammer) and **Run** (green triangle).
6. At runtime, start on **Overview**, load a scenario, press **START** or **+5 MIN** and explore all eight pages.

### Create a portable `.exe` folder using the batch file

Open a Windows terminal with Qt and CMake on PATH. Set `QTDIR` to your *own installed Qt kit directory* (example below; do not use it unless this exact path exists):

```bat
set "QTDIR=C:\Qt\6.8.3\mingw_64"
BUILD_WINDOWS.bat
```

The script compiles the app and runs `windeployqt` to copy the required Qt libraries/plugins into `dist/`. Start by double-clicking **`dist\RestaurantFlow.exe`**. When sharing, zip the **entire `dist` folder**, not just the executable. A native compiler runtime may also be required depending on your toolchain.

If CMake picks the wrong compiler, run the project through Qt Creator with the matching kit; deploy using Qt Creator's terminal and `windeployqt` on the compiled binary.

### Build using terminal (advanced)

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="path/to/Qt/kit" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build --output-on-failure
```

**Caution:** You cannot run a Windows `.exe` directly on Linux, and the Qt Widgets GUI requires a desktop environment (not a web browser).

## How to demonstrate (teacher)

1. **Overview:** Normal → advance 20 minutes. Explain that the simulation advances in discrete minutes and track reservations, kitchen queue and utilization.
2. **Reservations:** create VIP booking, discuss table capacities and max bipartite matching vs first-fit greedy. Show a capacity-shortage scenario.
3. **Floor & Routing:** select Table 9, read shortest path Kitchen → Aisle → Table. Dijkstra uses non-negative weighted corridors.
4. **Kitchen Queue:** switch FIFO, SJF and Priority Queue; advance 10 minutes and inspect ticket dispatch to three chefs.
5. **DAA Lab:** run Merge Sort, KMP, 0/1 Knapsack, Ford-Fulkerson and N-Queens.
6. **Benchmarks:** run identical input through different algorithms. Check PASS and compare milliseconds, then explain theory vs observed runtime.
7. **Scenario Report:** Generate 18 rows and compare changes in completion, delivery and wait; export CSV.

## Project file map

```text
RestaurantFlow_CPP/
├─ CMakeLists.txt             # Qt/C++ build
├─ BUILD_WINDOWS.bat          # Build and deploy Windows executable
├─ RUN_CORE_TESTS.sh          # Pure C++ tests, no GUI needed
├─ include/
│  ├─ algorithms.hpp         # Reusable algorithm interfaces
│  ├─ engine.hpp             # Restaurant data model + engine interface
│  └─ mainwindow.hpp         # Qt GUI interface
├─ src/
│  ├─ algorithms.cpp         # Algorithms implemented from scratch
│  ├─ engine.cpp             # Live scheduling, seating, routing, KPIs
│  ├─ mainwindow.cpp         # 8 GUI pages, chart, floor map, data files
│  └─ main.cpp               # Qt application entry point
├─ tests/
│  └─ test_core.cpp          # 23,000+ checks across sample and random data
├─ samples/
│  └─ reservations_sample.csv
└─ docs/
   ├─ ALGORITHM_MAPPING.md  # Algorithm and complexity reference
   └─ VIVA_SCRIPT_HINGLISH.md
```

## Import file format

`guest,guests,arrival_minute,duration,vip`

```csv
guest,guests,arrival_minute,duration,vip
"Aarav Mehta",4,0,30,0
"Isha Kapoor",2,5,35,1
```

Choose **Reservations → Import CSV**. It replaces seeded bookings; table layout and current simulation clock are preserved. To restart clock to 0, use **Overview → Reset + Load** *before importing*. The app also imports its own exported CSV schema.

## What is modeled vs not modeled

The program is a **discrete-time teaching simulator**, not a production restaurant POS. Booking arrival times are measured from `T+00:00`, not real-world clock time. Each party uses one table (no table joining); parties larger than the biggest table remain waiting. Three non-preemptive chefs handle one ticket at a time. Food is automatically prepared and marked served two simulated minutes after being ready (unless a dining party leaves earlier). Revenue is a demonstrative calculated metric, not actual payments. Shortest paths use an internally weighted corridor/service graph rather than real obstacle navigation. All charts are displayed inside the Qt interface. See the mapping guide for other demo-only algorithms.

## How the algorithm comparison is fair

All strategy combinations in the report use deterministic, identical scenario seeds with the same table stock and reservation arrivals. Different seating policies and kitchen dispatch policies are applied before the initial allocation. The report simulates 90 minutes per combination. Some strategies can tie, or perform worse, on specific workloads; this is expected and should be explained rather than promising unconditional gains.

## Running the core C++ tests without Qt (Linux/macOS)

```sh
./RUN_CORE_TESTS.sh
```

Or compile directly with any C++17 toolchain:

```sh
c++ -std=c++17 -O2 -Iinclude src/algorithms.cpp src/engine.cpp tests/test_core.cpp -o restaurant_tests
./restaurant_tests
```

**License:** Educational project sample. Observe Qt's applicable license for distribution.
# DAA_CLASS_QUESTIONS
BY Raghuvinder Singh
