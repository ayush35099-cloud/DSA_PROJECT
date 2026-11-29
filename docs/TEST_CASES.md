# Test Suite Documentation & Empirical Verification

## 1. Overview

This document presents the test specifications, test inputs, expected results, and actual execution outcomes for the **Railway Platform Allocation & Train Scheduling System**.

All test scenarios are implemented in `tests/test_runner.cpp` and compiled using C++17 with `-Wall -Wextra`.

---

## 2. Test Execution Summary

- **Total Test Cases**: 18
- **Passed**: 18
- **Failed**: 0
- **Success Rate**: 100.0%
- **Compiler**: MinGW GCC (C++17)

```text
========================================================
  RUNNING COMPLETE 18-SCENARIO AUTOMATED TEST SUITE    
  Railway Platform Allocation & Scheduling System      
========================================================

  [PASS] Test 01: Insert the first train
  [PASS] Test 02: Insert several trains
  [PASS] Test 03: Check Min-Heap ordering (Root has highest operational priority)
  [PASS] Test 04: Extract the highest-priority train successively
  [PASS] Test 05: Handle equal priorities with deterministic tie-breakers
  [PASS] Test 06: Allocate multiple available platforms without conflicts
  [PASS] Test 07: Attempt allocation when all platforms are occupied (safely rejected)
  [PASS] Test 08: Depart a train and release its platform
  [PASS] Test 09: Automatically allocate the next waiting train on platform release
  [PASS] Test 10: Update a waiting train's delay and verify Min-Heap reordering
  [PASS] Test 11: Search an existing train
  [PASS] Test 12: Search a nonexistent train (cleanly returns nullptr)
  [PASS] Test 13: Cancel a waiting train and remove safely from Min-Heap
  [PASS] Test 14: Cancel an assigned train, vacate platform, and auto-dispatch next
  [PASS] Test 15: Reject duplicate train numbers on registration
  [PASS] Test 16: Reject invalid input (time, priority, train number)
  [PASS] Test 17: Handle empty heap operations safely (peek, extractMin, allocation)
  [PASS] Test 18: Handle full capacity bounds enforcement safely

========================================================
  TEST SUMMARY: 18 / 18 TESTS PASSED (100% SUCCESS)
========================================================
```

---

## 3. Detailed Test Case Specifications

### TC-01: Insert the First Train
- **Objective**: Verify that inserting a single train into an empty system successfully populates the master registry and positions the train as the root of the Min-Heap.
- **Input**: Train #12001, Name: "Shatabdi Express", Arr: "06:00", Dep: "06:15", Priority: 2.
- **Expected Outcome**: `registerIncomingTrain` returns `true`; `totalRegistered == 1`; `waitingQueue.size() == 1`; `peek()->trainNumber == 12001`.
- **Status**: PASSED.

---

### TC-02: Insert Several Trains
- **Objective**: Verify that enqueuing multiple trains with varied routes and priorities increments registration counters properly without data corruption.
- **Input**: 4 trains: Shatabdi (#12001, P3), Rajdhani (#12002, P2), Vande Bharat (#12003, P2), Freight (#12004, P5).
- **Expected Outcome**: `totalRegistered == 4`; `waitingCount == 4`.
- **Status**: PASSED.

---

### TC-03: Check Min-Heap Ordering
- **Objective**: Ensure the Min-Heap comparator places an Emergency/VIP train (Priority 1) at the root regardless of later scheduled arrival.
- **Input**:
  - Train #30001 (Priority 5, Arr: 10:00)
  - Train #20001 (Priority 3, Arr: 09:00)
  - Train #10001 (Priority 1, Arr: 11:00)
  - Train #20002 (Priority 2, Arr: 08:00)
- **Expected Outcome**: Root element is Train #10001 (Priority 1).
- **Status**: PASSED.

---

### TC-04: Extract Highest-Priority Train Successively
- **Objective**: Verify that successive `allocateNextTrain` calls extract trains in strictly descending priority order (Priority 1, then Priority 2, then Priority 4).
- **Input**: Train #30001 (P4), Train #10001 (P1), Train #20001 (P2).
- **Expected Outcome**: First extracted = #10001; second extracted = #20001; waiting count decreases to 1.
- **Status**: PASSED.

---

### TC-05: Handle Equal Priorities with Deterministic Tie-Breakers
- **Objective**: When priority levels match, verify earlier arrival takes precedence. When arrival times also match, lower train number takes precedence.
- **Input**:
  - Train #12001 (P2, Arr: 07:00) vs Train #12002 (P2, Arr: 06:00) $\to$ #12002 must win.
  - Train #11005 (P1, Arr: 05:00) vs Train #11002 (P1, Arr: 05:00) $\to$ #11002 must win.
- **Expected Outcome**: Ties resolved deterministically; #12002 allocated before #12001; #11002 allocated before #11005.
- **Status**: PASSED.

---

### TC-06: Allocate Multiple Available Platforms
- **Objective**: Ensure consecutive allocations occupy distinct platform numbers without overlaps.
- **Input**: 3 available platforms; 3 incoming trains.
- **Expected Outcome**: Allocated to Platform 1, Platform 2, and Platform 3; `occupiedPlatforms == 3`; `availablePlatforms == 0`.
- **Status**: PASSED.

---

### TC-07: Attempt Allocation When All Platforms Occupied
- **Objective**: Prevent allocation when all station berths are occupied.
- **Input**: 2 platforms; 3 trains. Allocate twice, then attempt 3rd allocation.
- **Expected Outcome**: 3rd allocation returns `false`; error message indicates saturation; 3rd train remains safely queued at root of Min-Heap.
- **Status**: PASSED.

---

### TC-08: Depart a Train and Release Its Platform
- **Objective**: Transition train state to `DEPARTED`, release platform berth back to vacant pool.
- **Input**: Train #1001 allocated on Platform 1; invoke `departTrain(1001)`.
- **Expected Outcome**: Platform 1 released; `occupiedCount == 0`; train state is `DEPARTED`.
- **Status**: PASSED.

---

### TC-09: Automatically Allocate Next Waiting Train on Platform Release
- **Objective**: Verify automated dispatch cascade when a platform is freed while trains are waiting in Min-Heap.
- **Input**: 1 platform station. Train #1001 occupies Platform 1. Train #1002 waits in queue. Train #1001 departs.
- **Expected Outcome**: Train #1001 departs; Platform 1 is freed; Train #1002 is automatically berthed at Platform 1 without manual intervention.
- **Status**: PASSED.

---

### TC-10: Update Waiting Train Delay and Reorder Min-Heap
- **Objective**: Verify that adding delay to a waiting train updates its arrival time and triggers `updatePriority()` to sift down if overtaken.
- **Input**: Train #1001 (Arr: 06:00, Root), Train #1002 (Arr: 06:30). Add 60 min delay to #1001 (new arrival 07:00).
- **Expected Outcome**: Train #1002 becomes the new root; #1001 is repositioned lower in the heap.
- **Status**: PASSED.

---

### TC-11: Search Existing Train
- **Objective**: Confirm $O(n)$ search across master registry locates train and returns complete record.
- **Input**: Search Train #12951.
- **Expected Outcome**: Non-null pointer returned with matching details.
- **Status**: PASSED.

---

### TC-12: Search Nonexistent Train
- **Objective**: Confirm search for unregistered train number returns `nullptr` without crashing.
- **Input**: Search Train #99999.
- **Expected Outcome**: Returns `nullptr`.
- **Status**: PASSED.

---

### TC-13: Cancel a Waiting Train
- **Objective**: Cancel a waiting train, removing it from Min-Heap using `removeAt()` while retaining record in master registry marked `CANCELLED`.
- **Input**: 2 waiting trains; cancel root Train #1001.
- **Expected Outcome**: Heap size decrements; next train becomes root; Train #1001 state is `CANCELLED`.
- **Status**: PASSED.

---

### TC-14: Cancel an Assigned Train and Free Platform
- **Objective**: Cancel a train currently berthed on a platform. Platform must be vacated and auto-dispatched to next waiting train.
- **Input**: Train #1001 on Platform 1; Train #1002 waiting. Cancel #1001.
- **Expected Outcome**: #1001 marked `CANCELLED`; Platform 1 vacated; Platform 1 auto-allocated to #1002.
- **Status**: PASSED.

---

### TC-15: Reject Duplicate Train Numbers
- **Objective**: Ensure station cannot register two trains sharing the same numeric identifier.
- **Input**: Register Train #12345, then attempt registering #12345 again.
- **Expected Outcome**: Second attempt rejected with error message; total registered remains 1.
- **Status**: PASSED.

---

### TC-16: Reject Invalid Inputs (Boundary & Equivalence Testing)
- **Objective**: Verify input sanitization against out-of-range train numbers, malformed times, and invalid priority tiers.
- **Input**: Train number 99 (< 1000); Time "25:00"; Time "12:75"; Priority 9; Priority 0.
- **Expected Outcome**: All rejected with `false`.
- **Status**: PASSED.

---

### TC-17: Handle Empty Heap Operations Safely
- **Objective**: Verify that `peek()`, `extractMin()`, and `allocateNextTrain()` handle empty queues without segmentation faults.
- **Input**: Empty heap.
- **Expected Outcome**: `peek() == nullptr`; `extractMin() == nullptr`; `allocateNextTrain() == false`.
- **Status**: PASSED.

---

### TC-18: Handle Full Capacity Bounds Enforcement
- **Objective**: Verify heap boundary enforcement at maximum array limit ($N = 250$).
- **Input**: Insert 250 dummy trains until heap is full; attempt 251st insertion.
- **Expected Outcome**: Heap reports `isFull() == true`; 251st insertion fails safely; no memory corruption.
- **Status**: PASSED.
