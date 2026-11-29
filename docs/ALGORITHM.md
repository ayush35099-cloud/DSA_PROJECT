# Algorithmic Foundations & Workflow Procedures

## 1. Overview

This document specifies the algorithmic procedures, pseudocode, decision workflows, and formal complexity derivations implemented in the **Railway Platform Allocation & Train Scheduling System**.

---

## 2. Core Min-Heap Algorithms

### 2.1 Heapify-Up (Bubble-Up)
Restores the complete binary min-heap invariant after a new element is appended at the bottom level.

```
Algorithm HeapifyUp(index):
    While index > 0:
        p = Parent(index)
        If IsHigherPriority(heapArray[index], heapArray[p]):
            SwapNodes(index, p)
            index = p
        Else:
            Break
```

- **Recurrence Relation**: $T(h) = T(h - 1) + O(1)$, where $h$ is tree height.
- **Tree Height**: For complete binary tree with $n$ nodes, $h = \lfloor \log_2 n \rfloor$.
- **Time Complexity**: $O(\log n)$ worst-case, $O(1)$ best-case (when inserted node already satisfies heap property).
- **Space Complexity**: $O(1)$ auxiliary memory (iterative implementation).

---

### 2.2 Heapify-Down (Sift-Down / Bubble-Down)
Restores the min-heap invariant after the root node is replaced by the last element during extraction.

```
Algorithm HeapifyDown(index):
    smallest = index
    left = LeftChild(index)
    right = RightChild(index)

    If left < currentSize and IsHigherPriority(heapArray[left], heapArray[smallest]):
        smallest = left

    If right < currentSize and IsHigherPriority(heapArray[right], heapArray[smallest]):
        smallest = right

    If smallest != index:
        SwapNodes(index, smallest)
        HeapifyDown(smallest)
```

- **Time Complexity**: $O(\log n)$ worst-case (propagates from root to leaf), $O(1)$ best-case.
- **Space Complexity**: $O(\log n)$ stack frames for recursive call (bounded by $h \le 8$ for capacity 250).

---

### 2.3 Insertion (`insert`)
Inserts a new incoming train into the priority queue.

```
Algorithm Insert(train):
    If currentSize >= MAX_HEAP_CAPACITY:
        Return False (Overflow Protection)

    heapArray[currentSize] = train
    train.heapIndex = currentSize
    currentSize = currentSize + 1

    HeapifyUp(currentSize - 1)
    Return True
```

- **Time Complexity**: $O(\log n)$
- **Space Complexity**: $O(1)$

---

### 2.4 Extraction of Minimum (`extractMin`)
Removes and returns the highest-priority train from the root of the Min-Heap.

```
Algorithm ExtractMin():
    If currentSize == 0:
        Return Null (Underflow Protection)

    root = heapArray[0]
    root.heapIndex = -1
    currentSize = currentSize - 1

    If currentSize > 0:
        heapArray[0] = heapArray[currentSize]
        heapArray[0].heapIndex = 0
        heapArray[currentSize] = Null
        HeapifyDown(0)
    Else:
        heapArray[0] = Null

    Return root
```

- **Time Complexity**: $O(\log n)$
- **Space Complexity**: $O(1)$ auxiliary.

---

### 2.5 Dynamic Priority Rebalancing (`updatePriority`)
Invoked when a train's arrival time is delayed or its priority class is upgraded/downgraded.

```
Algorithm UpdatePriority(index):
    If index < 0 or index >= currentSize:
        Return False

    // If node became higher priority than parent, bubble up
    If index > 0 and IsHigherPriority(heapArray[index], heapArray[Parent(index)]):
        HeapifyUp(index)
    Else:
        // Otherwise sift down
        HeapifyDown(index)

    Return True
```

- **Time Complexity**: $O(\log n)$ (utilizes direct `heapIndex` lookup in $O(1)$ time).
- **Space Complexity**: $O(1)$ auxiliary.

---

### 2.6 Arbitrary Deletion (`removeAt`)
Removes a specific train from anywhere in the heap (e.g., when a waiting train is cancelled).

```
Algorithm RemoveAt(index):
    If index < 0 or index >= currentSize:
        Return False

    target = heapArray[index]
    target.heapIndex = -1
    currentSize = currentSize - 1

    If index == currentSize:
        heapArray[currentSize] = Null
        Return True

    // Move last element to deleted slot
    heapArray[index] = heapArray[currentSize]
    heapArray[index].heapIndex = index
    heapArray[currentSize] = Null

    UpdatePriority(index)
    Return True
```

- **Time Complexity**: $O(\log n)$

---

## 3. Platform Scheduling & Dispatch Algorithms

### 3.1 Automatic Platform Allocation Procedure
Triggered either manually from the menu or automatically upon platform release.

```
Algorithm AllocateNextTrain():
    1. If waitingQueue.IsEmpty():
           Return (False, "No trains waiting in queue")

    2. availPlatform = platformManager.FindAvailablePlatform()
    3. If availPlatform == -1:
           Return (False, "All platforms occupied; train remains queued")

    4. train = waitingQueue.ExtractMin()
    5. platformManager.AllocatePlatform(availPlatform, train, train.scheduledArrivalTime)

    6. train.state = ASSIGNED
    7. train.assignedPlatform = availPlatform
    8. train.actualArrivalTime = train.scheduledArrivalTime

    9. Return (True, "Allocated successfully")
```

- **Time Complexity**: $O(\log n + p)$, where $n$ is waiting queue size and $p$ is platform count ($p \le 10$). Since $p$ is constant, this is $O(\log n)$.

---

### 3.2 Departure & Automatic Dispatch Cascade
When a berthed train completes its scheduled turnaround:

```
Algorithm DepartTrain(trainNo):
    1. train = FindTrain(trainNo)
    2. If train == Null or train.state != ASSIGNED:
           Return (False, "Train is not currently berthed")

    3. freedPlatform = train.assignedPlatform
    4. platformManager.ReleasePlatform(freedPlatform)
    5. train.state = DEPARTED
    6. train.assignedPlatform = -1

    7. // Automatic Dispatch Cascade:
       If not waitingQueue.IsEmpty():
           nextTrain = waitingQueue.ExtractMin()
           platformManager.AllocatePlatform(freedPlatform, nextTrain, nextTrain.scheduledArrivalTime)
           nextTrain.state = ASSIGNED
           nextTrain.assignedPlatform = freedPlatform
           nextTrain.actualArrivalTime = nextTrain.scheduledArrivalTime
           Return (True, "Train departed; freed platform auto-allocated to next waiting train")
       Else:
           Return (True, "Train departed; platform is now vacant")
```

---

## 4. Comprehensive Algorithmic Complexity Matrix

| Operation | Function Signature | Primary Data Structure | Time Complexity (Best) | Time Complexity (Average) | Time Complexity (Worst) | Space Complexity |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Insert Train** | `MinHeap::insert()` | Array-backed Min-Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Extract Min** | `MinHeap::extractMin()` | Array-backed Min-Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Peek Root** | `MinHeap::peek()` | Array-backed Min-Heap | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| **Heapify Up** | `MinHeap::heapifyUp()` | Array-backed Min-Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Heapify Down** | `MinHeap::heapifyDown()` | Array-backed Min-Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Update Priority** | `MinHeap::updatePriority()` | Array-backed Min-Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Remove At Index**| `MinHeap::removeAt()` | Array-backed Min-Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Search in Heap** | `MinHeap::search()` | Linear array scan | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ |
| **Search Registry**| `TrainManager::findTrain()` | Master array scan | $O(1)$ | $O(N)$ | $O(N)$ | $O(1)$ |
| **Find Free Platform** | `PlatformManager::findAvailablePlatform()` | Fixed platform array | $O(1)$ | $O(p)$ | $O(p)$ | $O(1)$ |
| **Allocate Platform**| `TrainManager::allocateNextTrain()` | Min-Heap + Platform | $O(1)$ | $O(\log n + p)$| $O(\log n + p)$| $O(1)$ |
| **Depart & Auto-Dispatch**| `TrainManager::departTrain()` | Platform + Min-Heap | $O(1)$ | $O(\log n + p)$| $O(\log n + p)$| $O(1)$ |
| **Display All** | `TrainManager::displayAllTrains()` | Master array | $O(N)$ | $O(N)$ | $O(N)$ | $O(1)$ |

> **Notation**: $n$ = currently waiting trains in Min-Heap; $N$ = total registered trains in master registry; $p$ = configured physical platforms ($p \le 10$).
