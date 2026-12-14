# EV Charging Station - Dynamic Circular Queue (C)

## Problem
A linear queue can report false overflow when `rear` reaches the last array index,
even though earlier positions have become empty after departures.

## Solution
This C program implements a FIFO circular queue using dynamically allocated
memory. When the queue is full, its capacity doubles and elements are copied
in FIFO order into the new array.

## Compile and run
```bash
gcc -std=c11 -Wall -Wextra -pedantic circular_queue.c -o circular_queue
./circular_queue
```

## Demonstration
- Initial capacity: 6
- Arrivals: V1 through V8
- Departures: 5 vehicles (V1 through V5)
- Final waiting vehicles: V6, V7, V8
- Final capacity: 12
- Final front index: 5
- Final rear index: 7

## Complexity
Let `n` be the number of vehicles currently in the queue.

| Operation | Complexity |
|---|---|
| Enqueue, ordinary case | O(1) |
| Enqueue, when resize occurs | O(n) |
| Enqueue, amortized | O(1) |
| Dequeue | O(1) |
| Resize | O(n) |
| Space | O(n) |

The amortized enqueue cost is O(1) because capacity doubles, so expensive
copies occur only occasionally. The queue preserves FIFO order during resizing.

## SDG connection
Reusing available queue positions and expanding only when needed helps avoid
false overflow and unnecessary memory allocation, supporting more efficient
EV charging station queue management (SDG 11).
