# PriorityFlow – To-Do List Using Priority Queue (Binary Max Heap)

## Project overview
PriorityFlow is a Data Structures and Algorithms mini-project that manages tasks according to urgency. Each task receives a priority from 1 to 10. A **Binary Max Heap** is used so that the task with the highest priority is selected first.

- **1** = lowest priority
- **10** = highest priority
- `main.c` contains the console-based C implementation.
- `index.html` contains an interactive browser demonstration of the same concept.
- `sample-output.txt` contains an example console session.

## Repository contents
| File | Description |
|---|---|
| `main.c` | C program implementing a Binary Max Heap priority queue |
| `index.html` | Interactive web demonstration |
| `sample-output.txt` | Sample console output |
| `README.md` | Project documentation |

## Features in the C program
1. Add a task with a priority from 1 to 10.
2. Display pending tasks.
3. Execute the highest-priority task.
4. Update a task's priority.
5. Delete a pending task by ID.
6. Display the heap array and its levels.
7. Display completed tasks.

## Data structure
The program uses an array-based **Binary Max Heap**. For an element at index `i` (0-based):
- Parent: `(i - 1) / 2`
- Left child: `2 * i + 1`
- Right child: `2 * i + 2`

The max-heap property requires each parent priority to be greater than or equal to the priorities of its children.

## Time complexity
| Operation | Complexity |
|---|---:|
| Insert task | O(log n) |
| Get highest priority | O(1) |
| Execute / extract maximum | O(log n) |
| Update priority (after locating ID) | O(n) search + O(log n) heap repair |
| Delete by ID | O(n) search + O(log n) heap repair |
| Display tasks | O(n) |

## Compile and run
### GCC (Windows / Linux / macOS)
```bash
gcc main.c -o priorityflow
```
Run on Windows:
```bash
priorityflow.exe
```
Run on Linux/macOS:
```bash
./priorityflow
```

## Run the web demonstration
Open `index.html` in a modern web browser. No installation or server is required.

## Limitations
- The C program stores tasks in memory; data is not saved after the program exits.
- The C heap has a fixed capacity of 100 tasks.
- Tasks with equal priority do not have a guaranteed first-in-first-out order.
- The web demonstration is a separate JavaScript simulation for visual learning; the C implementation is in `main.c`.

## Learning outcomes
This project demonstrates priority queues, array representation of binary heaps, insertion using heapify-up, deletion of the root using heapify-down, and the practical use of heaps in task scheduling.
## 🌐 Live Website

**PriorityFlow – Priority-Based To-Do List Using Heap**

🚀 **[Click Here to Visit the Live Website](https://akash123akb.github.io/Priority-Based-To-Do-List-Using-Heap/)**

