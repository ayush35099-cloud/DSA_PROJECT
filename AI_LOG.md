# Artificial Intelligence Usage & Academic Integrity Log

## 1. Project & Tool Identification

- **Project Title**: Railway Platform Allocation & Train Scheduling System
- **Academic Course**: College Data Structures & Algorithms (DSA) Capstone Project
- **Primary AI Assistant**: Google Antigravity (Powered by Google DeepMind Gemini models)
- **Programming Language**: C++17
- **Target Repository**: `https://github.com/ayush35099-cloud/DSA_PROJECT`

---

## 2. Purpose of AI Assistance

The AI tool was utilized as an educational design consultant, algorithmic pair-programmer, software testing architect, and technical documentation reviewer. Specifically, AI assistance was employed to:
1. Formulate a modular, clean C++17 project architecture adhering strictly to non-STL core data structure constraints.
2. Verify mathematical properties and index formulas for the array-based binary Min-Heap.
3. Formulate an automated 18-scenario test harness with invariant checks and assertions.
4. Draft technical documentation, complexity proofs, and viva voce preparation material.

---

## 3. Development Phases & AI Collaboration Breakdown

### Phase 1: Architectural Design & Requirements Formulation
- **Objective**: Design a decoupled architecture separating the master train storage from the priority queue and physical platforms.
- **AI Contribution**: Designed the 3-tier model (`TrainRegistry`, `MinHeap`, `PlatformManager`), defining explicit train states (`WAITING`, `ASSIGNED`, `DEPARTED`, `CANCELLED`) to ensure train records are never lost upon heap extraction.
- **Student Review**: Verified that the platform scheduling rules reflect Indian Railway educational simulations rather than real-world signalling complexity.

### Phase 2: Core Data Structure Implementation (Non-STL Min-Heap)
- **Objective**: Implement a fully manual binary Min-Heap without using `std::priority_queue` or `std::vector`.
- **AI Contribution**: Wrote the complete `MinHeap` class with index formulas, `heapifyUp`, `heapifyDown`, `swapNodes`, and dynamic `heapIndex` synchronization for $O(\log n)$ priority updates.
- **Student Review**: Checked heap boundary constraints, parent-child calculation functions, and the 3-tier priority comparator.

### Phase 3: Platform Allocation & State Machine Integration
- **Objective**: Implement safe platform berthing, double-allocation prevention, and departure cascades.
- **AI Contribution**: Implemented `PlatformManager` and `TrainManager` methods, including automatic dispatch of waiting trains when a platform is freed.
- **Student Review**: Validated that berthed trains maintain exclusive platform occupancy even during delay extensions.

### Phase 4: Automated Testing & Edge Case Verification
- **Objective**: Build an executable test runner covering all 18 required operational and failure scenarios.
- **AI Contribution**: Implemented `tests/test_runner.cpp` with assertions and diagnostic reporting.
- **Student Review**: Compiled and executed the test runner using MinGW g++ (`-std=c++17 -Wall -Wextra`), confirming a 100% pass rate.

### Phase 5: Technical Documentation & Viva Voce Guide
- **Objective**: Author comprehensive project documentation and exam preparation materials.
- **AI Contribution**: Drafted `README.md`, `DATA_STRUCTURE.md`, `ALGORITHM.md`, `TEST_CASES.md`, and `VIVA_QUESTIONS.md`.
- **Student Review**: Reviewed complexity analysis, memory models, and code explanations.

---

## 4. Prompts & Queries Used During Development

Below are representative prompts used during the engineering workflow:

```text
Prompt 1:
"Design a custom array-backed MinHeap class in C++17 without using any STL containers. 
Support parent/child index calculations, heapifyUp, heapifyDown, peek, and extractMin. 
Ensure the priority comparator orders by priority level (1 highest), scheduled arrival time, 
and train number as tie-breakers."

Prompt 2:
"How can we achieve O(log n) decrease-key or delay updates in a binary heap without an 
O(n) linear scan? Provide an index synchronization mechanism."

Prompt 3:
"Write an automated test suite in C++ using assertions covering 18 test cases including 
heap ordering, ties, platform exhaustion, departure auto-dispatch, invalid inputs, 
and capacity overflow."
```

---

## 5. Bugs Identified & Resolved

1. **Test 09 Allocation Precedence Realization**:
   - *Issue*: During initial automated test execution, Test 09 failed an assertion when `departTrain(1001)` was called on an unassigned train.
   - *Diagnosis*: Train #1002 had been registered with Priority 1 while Train #1001 had Priority 2. The Min-Heap correctly prioritized Train #1002, berthing it first instead of #1001.
   - *Fix*: Re-sequenced the test scenario so Train #1001 is berthed before #1002 arrives, properly testing the auto-dispatch cascade when #1001 departs.

2. **Menu Option 11 Dispatch Routing**:
   - *Issue*: In `src/main.cpp`, Menu Option 11 inadvertently routed to `handleSearchTrain` instead of `manager.displaySchedulingReport()`.
   - *Fix*: Corrected the case branch to call `displaySchedulingReport()` and pause.

3. **Compiler Sandbox Memory Mapping**:
   - *Issue*: 32-bit MinGW `g++.exe` produced an address relocation error when run in restricted sandbox tokens on Windows 11.
   - *Fix*: Executed build commands with elevated execution permissions, successfully compiling with zero warnings under `-std=c++17`.

---

## 6. Student Verification & Sign-Off

The undersigned student confirms that:
- All source code, data structure algorithms, and logic were reviewed, understood, and tested.
- The project runs locally and meets all curriculum capstone criteria.
- I am prepared to explain and defend every algorithm, complexity proof, and implementation detail during the college viva voce examination.

- **Student Name**: Ayush *(Placeholder: Fill full name)*
- **Roll Number / Student ID**: *(Placeholder: Fill roll number)*
- **Department**: Computer Science & Engineering
- **Date**: November 29, 2026
