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

| Structure | Insert | Search/update | Dispatch | Total | Peak RAM MB |
|---|---|---|---|---|---|
| LinkedList | 7.3 | 3470.2 | 1160.1 | 4637.6 | 10.05 |
| BST | 50.6 | 3.6 | 2897.1 | 2951.2 | 10.04 |
| AVL | 61.9 | 2.6 | 2571.7 | 2636.1 | 10.03 |

At N = 100,000 AVL has the lowest total and the Linked List the highest. BST had a lower total than AVL at 25,000 and 50,000.
`nearest()` is O(n) in all three. Peak RAM is measured with `GetProcessMemoryInfo`, one process per structure and size,
and is nearly the same for all three.
Full report: `report/RidePulse_Report.pdf`.