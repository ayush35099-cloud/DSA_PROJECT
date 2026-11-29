# Data Structure Specification & Architectural Analysis

## 1. Executive Summary

The **Railway Platform Allocation & Train Scheduling System** employs a custom-engineered **Min-Heap (Binary Priority Queue)** as its primary algorithmic engine. The design strictly adheres to fundamental data structures principles by avoiding all C++ Standard Template Library (STL) collection containers (`std::vector`, `std::priority_queue`, `std::map`, `std::set`, `std::queue`, `std::list`), relying solely on fixed-capacity arrays, pointer-based referencing, and manual memory organization.

---

## 2. Core Data Structures Architecture

The system is architected around three cooperating data management tiers:

```
+-------------------------------------------------------------------------+
|                           Master Train Registry                         |
|                   Fixed Array: Train registry[200]                      |
|      (Persists all historical and active train records permanently)     |
+------------------------------------+------------------------------------+
                                     |
                +--------------------+--------------------+
                |                                         |
                v                                         v
+-------------------------------+       +---------------------------------+
|       Custom Min-Heap         |       |        Platform Manager         |
|   Array: Train* heapArray[250]|       | Platform platforms[5] (Fixed)   |
|   Tracks WAITING trains only  |       | Tracks ASSIGNED trains on track |
+-------------------------------+       +---------------------------------+
```

### 2.1 The Master Train Registry
- **Type**: Contiguous array `Train registry[MAX_REGISTRY_CAPACITY]` ($N = 200$).
- **Purpose**: Provides persistent, authoritative record storage for every train introduced into the station simulation.
- **Architectural Rationale**: In naive priority queue implementations, invoking `extractMin()` discards the extracted node. In a realistic railway station, however, berthing a train at a platform must not erase its route, scheduled timings, delay records, or identity. By storing the canonical train object inside the master registry and inserting only references (`Train*`) into the Min-Heap, data persistence is maintained across state transitions.

### 2.2 Lifecycle State Model
Every train record transitions through a strictly validated finite state machine:

```
      [Register]
          |
          v
     +---------+      Platform Free      +----------+      Departs      +----------+
     | WAITING | ----------------------> | ASSIGNED | ----------------> | DEPARTED |
     +---------+  (Min-Heap ExtractMin)  +----------+                   +----------+
          |                                   |
          | Cancel                            | Cancel
          v                                   v
     +---------------------------------------------+
     |                  CANCELLED                  |
     +---------------------------------------------+
```

1. **`WAITING`**: The train has arrived at the station outer approaches and is enqueued inside the Min-Heap priority queue awaiting platform allocation.
2. **`ASSIGNED`**: The train has been extracted from the Min-Heap and berthed at a specific, designated platform. Its platform number and arrival timestamp are recorded.
3. **`DEPARTED`**: The train has concluded its scheduled dwell time and cleared the platform. The platform is released back to the station pool, while the train record is archived for reporting.
4. **`CANCELLED`**: The train was cancelled due to operational disruption either while waiting in queue (removed from Min-Heap) or while occupying a platform (platform immediately vacated).

---

## 3. The Custom Min-Heap Implementation

### 3.1 Mathematical Array Mapping
The binary heap is represented as a complete binary tree packed into a zero-indexed array `Train* heapArray[MAX_HEAP_CAPACITY]`:

For any element at index $i$:
- **Parent Index**:
  $$\text{parent}(i) = \left\lfloor \frac{i - 1}{2} \right\rfloor$$
- **Left Child Index**:
  $$\text{leftChild}(i) = 2i + 1$$
- **Right Child Index**:
  $$\text{rightChild}(i) = 2i + 2$$
- **Root Element**: Located at index $0$.

### 3.2 Multi-Tier Priority Comparator
The ordering rule is designed to balance operational emergency handling with schedule predictability:

$$\text{Precedence}(A) > \text{Precedence}(B) \iff$$
1. **Rule 1 (Priority Class)**: $A.\text{priorityLevel} < B.\text{priorityLevel}$
   *(Numerical level 1 is highest priority: Emergency/VIP; Level 5 is lowest: Freight).*
2. **Rule 2 (Scheduled Arrival)**: If priority levels are identical:
   $$A.\text{arrivalMinutes} < B.\text{arrivalMinutes}$$
   *(The train scheduled to arrive earlier is granted earlier platform access).*
3. **Rule 3 (Deterministic Tie-Breaker)**: If priority and arrival minutes are identical:
   $$A.\text{trainNumber} < B.\text{trainNumber}$$
   *(Ensures total strict weak ordering without non-deterministic scheduling jitter).*

### 3.3 Dynamic Heap Index Synchronization (`heapIndex`)
A common limitation in standard binary heap implementations is the inability to perform efficient priority updates (decrease-key / increase-key) or arbitrary removals without an $O(n)$ linear search.

To solve this, each `Train` structure maintains a member variable:
```cpp
int heapIndex; // Current index of this train within heapArray[] (-1 if not in heap)
```
Whenever nodes are swapped during `heapifyUp` or `heapifyDown`, the indices are synchronized:
```cpp
void MinHeap::swapNodes(int i, int j) {
    Train* temp = heapArray[i];
    heapArray[i] = heapArray[j];
    heapArray[j] = temp;

    if (heapArray[i]) heapArray[i]->heapIndex = i;
    if (heapArray[j]) heapArray[j]->heapIndex = j;
}
```
**Benefits**:
- Updating a delayed train's priority or arrival time requires only $O(\log n)$ operations rather than $O(n + \log n)$.
- Cancelling an enqueued train occurs in $O(\log n)$ time.

---

## 4. Platform Manager Data Structure

### 4.1 Platform Record Representation
The station physical layout is modeled as a fixed collection `Platform platforms[MAX_PLATFORMS]` ($P = 5$):

```cpp
struct Platform {
    int platformNumber;                 // 1-based index (Platform 1 .. 5)
    bool isOccupied;                    // Mutual exclusion occupancy flag
    int occupiedTrainNumber;            // Train number currently docked (-1 if vacant)
    std::string trainName;              // Human-readable identifier
    std::string assignedAtTime;         // Timestamp when allocation occurred
    std::string expectedDepartureTime;  // Dwell clearing deadline
};
```

### 4.2 Invariants and Safety Guarantees
1. **Mutual Exclusion**: A platform cannot be allocated if `isOccupied == true`.
2. **Deterministic Allocation**: The allocation algorithm selects the lowest-indexed available platform (`findAvailablePlatform()`), ensuring predictable routing.
3. **Decoupled Lifecycle**: Berthed trains are tracked strictly inside `PlatformManager`, completely decoupled from the Min-Heap. Delayed berthed trains simply extend their `expectedDepartureTime` on the platform without interfering with waiting queue invariants.

---

## 5. Comparative Evaluation: Why Min-Heap?

| Data Structure | Insert Next Train | Extract Highest Priority | Update Delay / Key | Space Complexity | Assessment for Station Scheduling |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Unsorted Array** | $O(1)$ | $O(n)$ | $O(n)$ | $O(n)$ | Poor: Allocation requires full scan of all waiting trains. |
| **Sorted Array** | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ | Inefficient: Every incoming train triggers array shifting. |
| **Linked List (Unsorted)** | $O(1)$ | $O(n)$ | $O(n)$ | $O(n)$ | Poor cache locality; expensive search for next train. |
| **Linked List (Sorted)** | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ | Insertion requires sequential traversal. |
| **Stack (LIFO)** | $O(1)$ | $O(1)$ | $N/A$ | $O(n)$ | Unusable: Favors latest arrivals, violating fairness. |
| **FIFO Queue** | $O(1)$ | $O(1)$ | $N/A$ | $O(n)$ | Inadequate: Cannot prioritize emergency trains over freight. |
| **Self-Balancing BST** | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ | $O(n)$ | Excessive pointer overhead (3 pointers/node); complex rotations. |
| **Custom Min-Heap (Selected)** | **$O(\log n)$** | **$O(\log n)$** | **$O(\log n)$** | **$O(n)$** | **Optimal: Guaranteed logarithmic bounds, array compactness, zero pointer overhead.** |

---

## 6. Memory & Cache Efficiency Analysis

1. **Spatial Locality**: Storing pointers in a contiguous array `Train* heapArray[]` ensures cache lines are pre-fetched during `heapify` operations.
2. **Zero Dynamic Fragmentation**: The entire memory footprint is statically sized at initialization (`MAX_REGISTRY_CAPACITY = 200`, `MAX_HEAP_CAPACITY = 250`, `MAX_PLATFORMS = 10`), avoiding heap fragmentation, runtime memory leaks, or garbage collection pauses.
3. **Footprint**:
   - Master Registry: $200 \times \approx 160\text{ bytes} \approx 32\text{ KB}$
   - Min-Heap Array: $250 \times 8\text{ bytes} \approx 2\text{ KB}$
   - Platform Array: $10 \times \approx 120\text{ bytes} \approx 1.2\text{ KB}$
   - **Total Memory Consumption**: Under $40\text{ KB}$, well within L1 CPU cache boundaries.
