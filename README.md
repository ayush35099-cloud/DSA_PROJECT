# Railway Platform Allocation & Train Scheduling System
### College Data Structures & Algorithms (DSA) Capstone Project

[![Language: C++17](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![Build: CMake](https://img.shields.io/badge/Build-CMake%203.12%2B-brightgreen.svg)](https://cmake.org/)
[![Compiler: MinGW GCC](https://img.shields.io/badge/Compiler-MinGW%20GCC-orange.svg)](https://www.mingw-w64.org/)
[![Tests: 18/18 Passing](https://img.shields.io/badge/Tests-18%2F18%20Passed-success.svg)](docs/TEST_CASES.md)
[![License: Academic](https://img.shields.io/badge/License-Academic-lightgrey.svg)](LICENSE)

---

## 1. Project Title
**Railway Platform Allocation & Train Scheduling System**  
*An educational station scheduling simulation engineered around a custom, manually-implemented Min-Heap Priority Queue in modern C++17.*

---

## 2. Project Overview
This project models an interactive, menu-driven railway station operations system. It registers incoming trains, prioritizes them based on operational urgency, timetable constraints, and deterministic tie-breakers, allocates available station platforms, manages schedule disruptions and delays, and automatically dispatches waiting trains when platforms are vacated.

The core data structures are implemented **completely from scratch without using any C++ Standard Template Library (STL) collection containers** (`std::priority_queue`, `std::vector`, `std::map`, `std::unordered_map`, `std::set`, `std::queue`, or `std::list`). The system demonstrates how manual memory layout, fixed arrays, and heap algorithms solve complex scheduling challenges efficiently.

---

## 3. Real-World Problem Statement
Terminal railway stations encounter severe track and platform congestion during peak operating hours. Incoming trains converge on a limited number of physical platforms. When trains experience delays or emergency special trains arrive, manual and static scheduling fail, causing:
- Suboptimal platform idle times or bottleneck queues outside the station.
- Dangerous platform conflict attempts (attempting to route two trains to the same track).
- Unfair delays to high-priority services (e.g., medical relief, VIP specials, high-speed passenger trains) stuck behind lower-priority freight or empty rake movements.

An automated, priority-aware scheduling mechanism is required to guarantee mutual exclusion on platforms while dynamically allocating berths to the most critical waiting service.

---

## 4. Project Objectives
1. **Manual Data Structure Engineering**: Implement a complete binary Min-Heap from scratch using fixed arrays, implicit index arithmetic, bubble-up, and sift-down operations.
2. **Deterministic Priority Scheduling**: Establish a multi-tiered priority comparator evaluating operational class, arrival timetable, and deterministic tie-breaking.
3. **Platform Exclusivity & Safety**: Guarantee that no platform accommodates more than one train simultaneously.
4. **Data Persistence (Dual-Architecture)**: Decouple the priority queue from the master train storage so that extracting a train to berth it does not delete its historical or active record.
5. **Dynamic Disruption Management**: Support real-time delay updates with $O(\log n)$ heap re-balancing using internal heap index synchronization.
6. **Automated Dispatch Cascade**: Immediately detect platform release upon train departure and allocate the vacant platform to the next eligible waiting train.
7. **Comprehensive Verification**: Provide an automated 18-scenario test suite proving algorithmic correctness across all nominal and failure boundary states.

---

## 5. Why Min-Heap Was Selected
A Min-Heap represents the optimal data structure for real-time priority queues:
- **Root Invariant**: The highest-priority train is always positioned at the root ($i = 0$), enabling $O(1)$ immediate inspection via `peek()`.
- **Logarithmic Transitions**: Both inserting a newly arrived train and extracting the most urgent train operate in $O(\log n)$ worst-case time.
- **Cache-Friendly Memory**: Storing pointers in a contiguous array achieves superior spatial locality compared to linked trees.
- **Zero Overhead**: Does not require node allocation pointers or balance recomputation rotations (unlike AVL or Red-Black trees).

---

## 6. Why Alternative Data Structures Are Inadequate

| Candidate Data Structure | Insert Urgency | Extract Top Priority | Update Delay | Disqualification Rationale |
| :--- | :---: | :---: | :---: | :--- |
| **Unsorted Array** | $O(1)$ | $O(n)$ | $O(n)$ | Extracting top train requires scanning every waiting train on every allocation. |
| **Sorted Array** | $O(n)$ | $O(1)$ | $O(n)$ | Inserting a train requires shifting $O(n)$ elements across memory. |
| **Linked List** | $O(1)$ / $O(n)$ | $O(n)$ / $O(1)$ | $O(n)$ | Poor memory cache locality; expensive sequential traversals. |
| **Stack (LIFO)** | $O(1)$ | $O(1)$ | N/A | Unusable: Serves latest arrivals first, starving previously waiting trains. |
| **FIFO Queue** | $O(1)$ | $O(1)$ | N/A | Inadequate: Cannot prioritize an emergency train over an earlier-arrived freight. |
| **Binary Search Tree** | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ | Vulnerable to $O(n)$ degradation if skewed; 16-24 bytes of pointer overhead per node. |
| **Custom Min-Heap (Selected)** | **$O(\log n)$** | **$O(\log n)$** | **$O(\log n)$** | **Optimal balance of logarithmic bounds, array compactness, and zero pointer overhead.** |

---

## 7. System Architecture

```
+---------------------------------------------------------------------------------+
|                        CONSOLE USER INTERFACE (main.cpp)                        |
|   Interactive 12-Option Menu | Safe Input Validation | ANSI/ASCII Formatting    |
+----------------------------------------+----------------------------------------+
                                         |
                                         v
+---------------------------------------------------------------------------------+
|                          TRAIN MANAGER (TrainManager.cpp)                       |
|   Orchestration Layer | Lifecycle State Machine | Automated Dispatch Engine     |
+-------------------+------------------------------------+--------------------+
                    |                                    |
                    v                                    v
+---------------------------------------+  +--------------------------------------+
|    MASTER TRAIN REGISTRY (Train.h)    |  |       PLATFORM MANAGER (Platform.h)  |
|  Fixed Array: Train registry[200]     |  |   Fixed Array: Platform platforms[5] |
|  Tracks WAITING, ASSIGNED, DEPARTED,  |  |   Physical Platform Berths & Mutex   |
|  and CANCELLED states permanently     |  |   Prevents simultaneous occupancy    |
+-------------------+-------------------+  +--------------------------------------+
                    |
                    v (Pointers to WAITING trains)
+---------------------------------------------------------------------------------+
|                         CUSTOM MIN-HEAP (MinHeap.cpp)                           |
|   Array: Train* heapArray[250] | HeapifyUp | HeapifyDown | swapNodes            |
|   Tracks heapIndex for O(log n) dynamic priority adjustments                    |
+---------------------------------------------------------------------------------+
```

---

## 8. Data Structure Design

### 8.1 The Multi-Tier Priority Comparator
A train $A$ precedes train $B$ in scheduling eligibility ($A < B$ in Min-Heap) under the following deterministic hierarchy:
1. **Tier 1 (Priority Class)**:
   - Priority 1: Emergency / VIP / Medical Relief (Highest)
   - Priority 2: Superfast Express / Rajdhani / Vande Bharat
   - Priority 3: Express / Mail
   - Priority 4: Passenger / Ordinary Local
   - Priority 5: Freight / Goods (Lowest)
   *Condition*: `A.priorityLevel < B.priorityLevel`
2. **Tier 2 (Timetable Precedence)**:
   If priority levels match, the train with the earlier scheduled arrival time (in minutes from 00:00) takes precedence.  
   *Condition*: `A.arrivalMinutes < B.arrivalMinutes`
3. **Tier 3 (Deterministic Tie-Breaker)**:
   If priority and arrival time are identical, lower train number takes precedence.  
   *Condition*: `A.trainNumber < B.trainNumber`

### 8.2 Dynamic Heap Index Synchronization (`heapIndex`)
To update a train's priority or handle delays in $O(\log n)$ time without an $O(n)$ linear search:
- Each `Train` object stores its current index in `heapArray[]` (`train->heapIndex`).
- When two nodes $i$ and $j$ swap during `heapifyUp` or `heapifyDown`, their `heapIndex` fields are updated simultaneously.
- When delayed, the system retrieves `train->heapIndex` in $O(1)$ and invokes `updatePriority()`, re-balancing the heap in $O(\log n)$ time.

---

## 9. Heap Diagram with Concrete Example

Consider 5 trains registered into the system:
1. `T1`: Train #90012, Freight (Priority 5, Arr: 05:45)
2. `T2`: Train #12616, Express (Priority 3, Arr: 08:00)
3. `T3`: Train #12002, Shatabdi (Priority 2, Arr: 07:15)
4. `T4`: Train #12301, Rajdhani (Priority 2, Arr: 06:30)
5. `T5`: Train #11001, Emergency Special (Priority 1, Arr: 07:30)

### Min-Heap Complete Binary Tree Structure:
```
                      [0] Train #11001 (Priority 1, Arr: 07:30)  <-- ROOT (Highest Priority)
                                      /                        \
                                     /                          \
            [1] Train #12301 (P2, 06:30)            [2] Train #12616 (P3, 08:00)
                    /                  \
                   /                    \
  [3] Train #90012 (P5, 05:45)   [4] Train #12002 (P2, 07:15)
```

### Contiguous Heap Array Representation:
```text
Index:        [0]        [1]        [2]        [3]        [4]
Train No:    11001      12301      12616      90012      12002
Priority:    P1         P2         P3         P5         P2
Arr. Time:   07:30      06:30      08:00      05:45      07:15
Parent:      ROOT       [0]        [0]        [1]        [1]
Left Child:  [1]        [3]        -          -          -
Right Child: [2]        [4]        -          -          -
```
*Notice: Even though Freight Train #90012 arrived earliest at 05:45, Emergency Train #11001 sits at the root because Priority 1 dominates Priority 5.*

---

## 10. Operations and Time Complexities

| Operation | Method Signature | Time Complexity (Best) | Time Complexity (Average) | Time Complexity (Worst) | Space Complexity |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **Insert Train** | `MinHeap::insert()` | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Extract Min** | `MinHeap::extractMin()` | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Peek Root** | `MinHeap::peek()` | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| **Heapify Up** | `MinHeap::heapifyUp()` | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Heapify Down** | `MinHeap::heapifyDown()` | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Search in Heap** | `MinHeap::search()` | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ |
| **Search in Registry**| `TrainManager::findTrain()` | $O(1)$ | $O(N)$ | $O(N)$ | $O(1)$ |
| **Find Free Platform**| `PlatformManager::findAvailablePlatform()` | $O(1)$ | $O(p)$ | $O(p)$ | $O(1)$ |
| **Allocate Platform** | `TrainManager::allocateNextTrain()` | $O(1)$ | $O(\log n + p)$ | $O(\log n + p)$ | $O(1)$ |
| **Depart & Auto-Dispatch**| `TrainManager::departTrain()` | $O(1)$ | $O(\log n + p)$ | $O(\log n + p)$ | $O(1)$ |

> *Legend*: $n$ = waiting trains in heap; $N$ = total registered trains ($N \le 200$); $p$ = station platforms ($p = 5$).

---

## 11. Platform Scheduling Algorithm

```
Step 1: Verify that waitingQueue is not empty. If empty, abort allocation.
Step 2: Query platformManager to find lowest-indexed vacant platform (Platform 1 .. 5).
Step 3: If no platform is vacant:
          Inform user that all berths are occupied.
          Retain train at root of Min-Heap.
          Abort allocation safely.
Step 4: If platform k is available:
          Execute extractMin() on Min-Heap (removes highest-priority waiting train).
          Mark platform k as OCCUPIED.
          Record occupiedTrainNumber, trainName, and current arrival timestamp.
          Transition train lifecycle state: WAITING -> ASSIGNED.
          Update train.assignedPlatform = k.
Step 5: Output confirmation banner and display updated live platform occupancy table.
```

---

## 12. Installation Instructions

### Prerequisites
- Windows 10 / 11, Linux, or macOS.
- C++17 compatible compiler:
  - **MinGW GCC 6.3+** (Windows)
  - **Clang 8.0+**
  - **MSVC 2017+**
- (Optional) **CMake 3.12+**

### Clone Repository
```bash
git clone https://github.com/ayush35099-cloud/DSA_PROJECT.git
cd DSA_PROJECT
```

---

## 13. Compilation Instructions

### Option A: Direct MinGW / GCC Compilation (Recommended)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o railway_system.exe
```

To compile the automated test runner:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_runner.cpp src/MinHeap.cpp src/PlatformManager.cpp src/TrainManager.cpp src/Utilities.cpp -o test_runner.exe
```

### Option B: CMake Build
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

---

## 14. Execution Instructions

### Launch Main Console Application
```powershell
.\railway_system.exe
```

### Run Automated Test Suite
```powershell
.\test_runner.exe
```
*(Or via CTest inside the `build/` directory)*:
```bash
ctest --output-on-failure
```

---

## 15. Sample Console Output

```text
================================================================================
      WELCOME TO RAILWAY PLATFORM ALLOCATION & SCHEDULING SYSTEM
             College DSA Capstone Project (C++17)
   Core Engine: Manual Min-Heap (Priority Queue) & Station Manager
================================================================================

Would you like to pre-load realistic Indian Railway sample trains? (y/n): y
  [SUCCESS] 7 sample trains pre-loaded into Min-Heap across all priority classes!

========================================
 RAILWAY PLATFORM ALLOCATION SYSTEM    
========================================
1. Add Incoming Train
2. Allocate Platform
3. View All Trains
4. View Waiting Trains
5. View Platform Status
6. Update Train Delay
7. Mark Train as Departed
8. Cancel Train
9. Search Train
10. Display Min-Heap
11. Scheduling Report
12. Exit
----------------------------------------
Enter your choice: 2

================================================================================
   AUTOMATIC PLATFORM ALLOCATION
================================================================================
  [ALLOCATION SUCCESSFUL]
  Train #11001 (Medical Relief Special) allocated to Platform 1 [Priority: 1, Arrival: 07:30].

=== STATION PLATFORM LIVE OCCUPANCY STATUS ===
Available: 4 | Occupied: 1 | Total Platforms: 5

Platform    Status        Train No    Train Name                Assigned At     Exp. Departure  
------------------------------------------------------------------------------------------------
Platform 1  OCCUPIED      11001       Medical Relief Special    07:30           07:50           
Platform 2  AVAILABLE     ---         ---                       ---             ---             
Platform 3  AVAILABLE     ---         ---                       ---             ---             
Platform 4  AVAILABLE     ---         ---                       ---             ---             
Platform 5  AVAILABLE     ---         ---                       ---             ---             
------------------------------------------------------------------------------------------------
```

---

## 16. Test Cases & Verification
The project includes 18 automated tests in `tests/test_runner.cpp`:
1. **TC-01**: Insert the first train.
2. **TC-02**: Insert multiple trains.
3. **TC-03**: Verify Min-Heap ordering (Priority 1 root dominance).
4. **TC-04**: Extract highest priority trains successively.
5. **TC-05**: Deterministic tie-breaking (Arrival time then Train number).
6. **TC-06**: Allocate across multiple available platforms without conflicts.
7. **TC-07**: Safely reject allocation when all platforms are full.
8. **TC-08**: Depart a berthed train and release its platform.
9. **TC-09**: Automatic dispatch cascade to next waiting train upon platform release.
10. **TC-10**: Update waiting train delay and dynamically re-balance Min-Heap.
11. **TC-11**: Search an existing train in master registry ($O(N)$).
12. **TC-12**: Search a non-existent train (graceful `nullptr`).
13. **TC-13**: Cancel a waiting train and remove safely from heap.
14. **TC-14**: Cancel an assigned train, vacate platform, and auto-dispatch next.
15. **TC-15**: Reject duplicate train numbers during registration.
16. **TC-16**: Reject invalid time format, invalid priority, and invalid train numbers.
17. **TC-17**: Safe handling of empty heap operations (`peek`, `extractMin`).
18. **TC-18**: Enforce maximum array capacity bounds without memory overflow.

*(Complete test specifications available in [`docs/TEST_CASES.md`](docs/TEST_CASES.md))*.

---

## 17. Limitations
- **Educational Simulation**: Models station platform scheduling as a discrete-event educational simulation; does not integrate with live Indian Railways APIs or real-time signalling interlocks.
- **Fixed Platform Count**: Default platform count is configured to 5 (expandable up to 10 in code).
- **Single Station Scope**: Focuses on scheduling at a single terminal station rather than multi-station block section network routing.

---

## 18. Future Improvements
- **Platform Track Compatibility**: Differentiating between electrified high-speed rake platforms and diesel goods loops.
- **Dynamic Platform Re-allocation**: Automated conflict resolution if an assigned train suffers an indefinite breakdown.
- **Persistent File Storage**: Exporting master train schedules and historical reports to JSON/CSV files.
- **Multi-Station Graph Network**: Combining Dijkstra's Shortest Path algorithm with the Min-Heap scheduler for end-to-end railway network simulation.

---

## 19. Team Information
- **Lead Developer**: Ayush (GitHub: [@ayush35099-cloud](https://github.com/ayush35099-cloud))
- **Role**: Software Engineering, Data Structures & Algorithm Design
- **Department**: Computer Science & Engineering
- **Institution**: *(College / University Placeholder)*

---

## 20. References
1. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). *Introduction to Algorithms* (3rd ed.). MIT Press. (Chapter 6: Heapsort & Priority Queues).
2. Sedgewick, R., & Wayne, K. (2011). *Algorithms* (4th ed.). Addison-Wesley Professional.
3. Stroustrup, B. (2013). *The C++ Programming Language* (4th ed.). Addison-Wesley.
4. Indian Railways Operating Code (Signalling and Interlocking Rules for Platform Berthing).
