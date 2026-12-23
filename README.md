# RidePulse

Fakeha Kashf, 250201005, CS6A

Ride-hailing driver dispatch benchmark in C++, comparing three data structures written from scratch.

## Problem
Each driver has an ID, a distance (km) and an availability flag. The system must add drivers,
search by ID, update availability and dispatch the nearest available driver.

## Data structures
| Structure | Insert | Search by ID | Nearest available | Space |
|---|---|---|---|---|
| Linked List | O(1) | O(n) | O(n) | O(n) |
| BST (keyed by ID) | O(log n) average, O(n) worst | O(log n) average, O(n) worst | O(n) | O(n) |
| AVL (keyed by ID) | O(log n) | O(log n) | O(n) | O(n) |

## Dataset
Synthetic, generated with a fixed seed: 10,000, 25,000, 50,000 and 100,000 records.
Columns: `id,distance_km,available`. See `data/sample_drivers.csv`.

## Build and run (from the project root)
    g++ -O2 -std=c++17 data_scripts/generate_data.cpp -o gen
    ./gen
    g++ -O2 -std=c++17 src/main.cpp -o ridepulse -lpsapi
    ./ridepulse

`-lpsapi` is for Windows only (leave it out on Linux). On Windows use `gen.exe` and `ridepulse.exe`. Menu option 6 runs the benchmark and writes `results.csv`.

## Benchmark summary (N = 100,000, times in ms)
Workload: 9,000 search/update operations and 1,000 dispatches. Intel i5-8250U, 8 GB RAM, Windows 11.

| Structure | Insert | Search/update | Dispatch | Total | Memory MB |
|---|---|---|---|---|---|
| LinkedList | 5.9 | 3883.6 | 1048.0 | 4937.6 | 3.05 |
| BST | 33.9 | 2.1 | 2914.4 | 2950.4 | 3.81 |
| AVL | 38.8 | 1.5 | 2403.2 | 2443.4 | 3.81 |

AVL has the lowest total and the Linked List the highest for this workload. `nearest()` is O(n) in all three.
Memory is calculated as node size x node count. Full report: `report/RidePulse_Report.pdf`.