# Sorting benchmark

Random int arrays, seed 42. Each algorithm receives the same input for each size. One run per size; only sorting is timed. Results checked against std::sort. Times in milliseconds.

| Algorithm | 10 000 (ms) | 100 000 (ms) |
|---|---:|---:|
| Classic bubble | 69.698 | 13105.753 |
| Bubble (no swaps) | 132.575 | 13975.312 |
| Bubble (last swap) | 69.606 | 13628.729 |
| Shaker | 76.620 | 9737.286 |
| Shaker (last swap) | 75.796 | 9695.506 |
| Odd-even | 52.098 | 8579.953 |
| Comb | 0.602 | 8.697 |
| Selection | 21.419 | 2089.119 |
| Insertion | 10.098 | 1029.430 |
| Binary insertion | 2.909 | 240.492 |
| Shell | 0.788 | 9.251 |
| Quick (median of three) | 0.588 | 6.471 |
| Merge | 1.006 | 7.372 |
| Heap | 0.615 | 7.747 |
| Introsort | 0.972 | 5.106 |
| MSD | 0.998 | 9.069 |
| LSD | 0.338 | 1.913 |
