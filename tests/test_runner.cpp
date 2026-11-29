#include "TrainManager.h"
#include "Utilities.h"
#include <iostream>
#include <cassert>
#include <string>

// Test reporting helper
static int testsPassed = 0;
static int totalTests = 18;

void reportPass(int testNum, const std::string& desc) {
    testsPassed++;
    std::cout << "  [PASS] Test " << (testNum < 10 ? "0" : "") << testNum
              << ": " << desc << "\n";
}

// 1. Insert the first train
void test01_insertFirstTrain() {
    TrainManager tm(3);
    std::string err;
    bool ok = tm.registerIncomingTrain(12001, "Shatabdi Express", "NDLS", "BPL", "06:00", "06:15", 2, err);
    assert(ok == true);
    assert(tm.getTotalRegistered() == 1);
    assert(tm.getWaitingCount() == 1);
    assert(tm.getMinHeap().peek() != nullptr);
    assert(tm.getMinHeap().peek()->trainNumber == 12001);
    reportPass(1, "Insert the first train");
}

// 2. Insert several trains
void test02_insertSeveralTrains() {
    TrainManager tm(3);
    std::string err;
    tm.registerIncomingTrain(12001, "Shatabdi", "NDLS", "BPL", "08:00", "08:15", 3, err);
    tm.registerIncomingTrain(12002, "Rajdhani", "HWH", "NDLS", "07:00", "07:15", 2, err);
    tm.registerIncomingTrain(12003, "Vande Bharat", "BSB", "NDLS", "06:30", "06:45", 2, err);
    tm.registerIncomingTrain(12004, "Freight", "TKD", "UMB", "05:00", "06:00", 5, err);
    assert(tm.getTotalRegistered() == 4);
    assert(tm.getWaitingCount() == 4);
    reportPass(2, "Insert several trains");
}

// 3. Check Min-Heap ordering
void test03_checkMinHeapOrdering() {
    TrainManager tm(3);
    std::string err;
    // Insert with mixed priorities and arrival times
    tm.registerIncomingTrain(30001, "Freight 1", "A", "B", "10:00", "11:00", 5, err);
    tm.registerIncomingTrain(20001, "Express 1", "A", "B", "09:00", "09:30", 3, err);
    tm.registerIncomingTrain(10001, "Emergency 1", "A", "B", "11:00", "11:30", 1, err); // Priority 1 is highest!
    tm.registerIncomingTrain(20002, "Superfast 1", "A", "B", "08:00", "08:30", 2, err);

    // Root MUST be Emergency 1 (Priority 1) despite arriving later
    const Train* root = tm.getMinHeap().peek();
    assert(root != nullptr);
    assert(root->trainNumber == 10001);
    assert(root->priorityLevel == 1);
    reportPass(3, "Check Min-Heap ordering (Root has highest operational priority)");
}

// 4. Extract the highest-priority train
void test04_extractHighestPriorityTrain() {
    TrainManager tm(3);
    std::string err;
    tm.registerIncomingTrain(30001, "Low Priority", "A", "B", "10:00", "11:00", 4, err);
    tm.registerIncomingTrain(10001, "Top Priority", "A", "B", "12:00", "12:30", 1, err);
    tm.registerIncomingTrain(20001, "Mid Priority", "A", "B", "09:00", "09:30", 2, err);

    int allocTrain, allocPlat;
    std::string msg;
    bool ok1 = tm.allocateNextTrain(allocTrain, allocPlat, msg);
    assert(ok1 == true);
    assert(allocTrain == 10001); // Priority 1 extracted first

    bool ok2 = tm.allocateNextTrain(allocTrain, allocPlat, msg);
    assert(ok2 == true);
    assert(allocTrain == 20001); // Priority 2 extracted next

    assert(tm.getWaitingCount() == 1);
    reportPass(4, "Extract the highest-priority train successively");
}

// 5. Handle equal priorities (Tie-breakers: Arrival Time then Train Number)
void test05_handleEqualPriorities() {
    TrainManager tm(3);
    std::string err;
    // Both Priority 2, but 12002 arrives earlier (06:00 vs 07:00)
    tm.registerIncomingTrain(12001, "Later Superfast", "A", "B", "07:00", "07:30", 2, err);
    tm.registerIncomingTrain(12002, "Earlier Superfast", "A", "B", "06:00", "06:30", 2, err);

    const Train* root = tm.getMinHeap().peek();
    assert(root != nullptr);
    assert(root->trainNumber == 12002); // Earlier arrival wins

    // Test identical priority AND identical arrival time -> lower train number wins
    tm.registerIncomingTrain(11005, "Tie High", "A", "B", "05:00", "05:30", 1, err);
    tm.registerIncomingTrain(11002, "Tie Low", "A", "B", "05:00", "05:30", 1, err);

    int allocTrain, allocPlat;
    std::string msg;
    tm.allocateNextTrain(allocTrain, allocPlat, msg);
    assert(allocTrain == 11002); // 11002 < 11005
    reportPass(5, "Handle equal priorities with deterministic tie-breakers");
}

// 6. Allocate multiple available platforms
void test06_allocateMultiplePlatforms() {
    TrainManager tm(3); // 3 platforms available
    std::string err;
    tm.registerIncomingTrain(1001, "Train 1", "A", "B", "06:00", "06:30", 2, err);
    tm.registerIncomingTrain(1002, "Train 2", "A", "B", "06:15", "06:45", 2, err);
    tm.registerIncomingTrain(1003, "Train 3", "A", "B", "06:30", "07:00", 2, err);

    int t1, p1, t2, p2, t3, p3;
    std::string msg;
    assert(tm.allocateNextTrain(t1, p1, msg) == true);
    assert(tm.allocateNextTrain(t2, p2, msg) == true);
    assert(tm.allocateNextTrain(t3, p3, msg) == true);

    assert(p1 == 1);
    assert(p2 == 2);
    assert(p3 == 3);
    assert(tm.getOccupiedPlatformCount() == 3);
    assert(tm.getAvailablePlatformCount() == 0);
    reportPass(6, "Allocate multiple available platforms without conflicts");
}

// 7. Attempt allocation when all platforms are occupied
void test07_attemptAllocationWhenFull() {
    TrainManager tm(2); // Only 2 platforms
    std::string err, msg;
    tm.registerIncomingTrain(1001, "T1", "A", "B", "06:00", "06:30", 2, err);
    tm.registerIncomingTrain(1002, "T2", "A", "B", "06:15", "06:45", 2, err);
    tm.registerIncomingTrain(1003, "T3", "A", "B", "06:30", "07:00", 2, err);

    int t, p;
    tm.allocateNextTrain(t, p, msg); // Takes Plat 1
    tm.allocateNextTrain(t, p, msg); // Takes Plat 2

    // Third allocation MUST fail safely
    bool ok = tm.allocateNextTrain(t, p, msg);
    assert(ok == false);
    assert(t == -1);
    assert(tm.getWaitingCount() == 1); // Train remains safely queued in Min-Heap
    reportPass(7, "Attempt allocation when all platforms are occupied (safely rejected)");
}

// 8. Depart a train and release its platform
void test08_departTrainReleasePlatform() {
    TrainManager tm(2);
    std::string err, msg;
    tm.registerIncomingTrain(1001, "T1", "A", "B", "06:00", "06:30", 2, err);

    int t, p;
    tm.allocateNextTrain(t, p, msg);
    assert(tm.getOccupiedPlatformCount() == 1);

    int freedPlat, nextT, nextP;
    bool ok = tm.departTrain(1001, freedPlat, nextT, nextP, msg);
    assert(ok == true);
    assert(freedPlat == 1);
    assert(tm.getOccupiedPlatformCount() == 0);
    assert(tm.getAvailablePlatformCount() == 2);

    const Train* departedTrain = tm.findTrain(1001);
    assert(departedTrain != nullptr);
    assert(departedTrain->state == TrainState::DEPARTED);
    reportPass(8, "Depart a train and release its platform");
}

// 9. Automatically allocate the next waiting train upon departure
void test09_autoAllocateNextWaitingTrain() {
    TrainManager tm(1); // 1 platform only
    std::string err, msg;
    // Train 1001 arrives first and is allocated Platform 1
    tm.registerIncomingTrain(1001, "T1", "A", "B", "06:00", "06:30", 2, err);
    int t, p;
    bool allocOk = tm.allocateNextTrain(t, p, msg);
    assert(allocOk == true);
    assert(t == 1001);
    assert(p == 1);

    // Train 1002 arrives while Platform 1 is busy; waits in Min-Heap
    tm.registerIncomingTrain(1002, "T2", "A", "B", "06:15", "06:45", 1, err);
    assert(tm.getWaitingCount() == 1);

    // Train 1001 departs, releasing Platform 1 -> Train 1002 auto-allocated immediately
    int freedPlat, nextT, nextP;
    bool ok = tm.departTrain(1001, freedPlat, nextT, nextP, msg);
    assert(ok == true);
    assert(freedPlat == 1);
    assert(nextT == 1002); // 1002 was auto-allocated
    assert(nextP == 1);
    assert(tm.getOccupiedPlatformCount() == 1);
    assert(tm.getWaitingCount() == 0);

    const Train* autoAssigned = tm.findTrain(1002);
    assert(autoAssigned != nullptr);
    assert(autoAssigned->state == TrainState::ASSIGNED);
    assert(autoAssigned->assignedPlatform == 1);
    reportPass(9, "Automatically allocate the next waiting train on platform release");
}

// 10. Update a waiting train's delay and reorder Min-Heap
void test10_updateWaitingTrainDelay() {
    TrainManager tm(3);
    std::string err, msg;
    // T1 and T2 both Priority 2. T1 arrives at 06:00, T2 at 06:30
    tm.registerIncomingTrain(1001, "T1", "A", "B", "06:00", "06:30", 2, err);
    tm.registerIncomingTrain(1002, "T2", "A", "B", "06:30", "07:00", 2, err);

    assert(tm.getMinHeap().peek()->trainNumber == 1001);

    // Delay T1 by 60 minutes -> new arrival 07:00, so T2 (06:30) becomes root!
    bool ok = tm.updateTrainDelay(1001, 60, -1, msg);
    assert(ok == true);

    const Train* newRoot = tm.getMinHeap().peek();
    assert(newRoot != nullptr);
    assert(newRoot->trainNumber == 1002); // T2 is now highest priority!
    assert(tm.findTrain(1001)->delayMinutes == 60);
    assert(tm.findTrain(1001)->scheduledArrivalTime == "07:00");
    reportPass(10, "Update a waiting train's delay and verify Min-Heap reordering");
}

// 11. Search an existing train
void test11_searchExistingTrain() {
    TrainManager tm(3);
    std::string err;
    tm.registerIncomingTrain(12951, "Mumbai Rajdhani", "BCT", "NDLS", "16:30", "17:00", 2, err);

    const Train* t = tm.findTrain(12951);
    assert(t != nullptr);
    assert(t->trainName == "Mumbai Rajdhani");
    assert(t->source == "BCT");
    assert(t->destination == "NDLS");
    reportPass(11, "Search an existing train");
}

// 12. Search a nonexistent train
void test12_searchNonexistentTrain() {
    TrainManager tm(3);
    const Train* t = tm.findTrain(99999);
    assert(t == nullptr);
    reportPass(12, "Search a nonexistent train (cleanly returns nullptr)");
}

// 13. Cancel a waiting train
void test13_cancelWaitingTrain() {
    TrainManager tm(3);
    std::string err, msg;
    tm.registerIncomingTrain(1001, "T1", "A", "B", "06:00", "06:30", 2, err);
    tm.registerIncomingTrain(1002, "T2", "A", "B", "06:15", "06:45", 2, err);

    assert(tm.getWaitingCount() == 2);
    bool ok = tm.cancelTrain(1001, msg);
    assert(ok == true);
    assert(tm.getWaitingCount() == 1);
    assert(tm.getMinHeap().peek()->trainNumber == 1002);

    const Train* t = tm.findTrain(1001);
    assert(t != nullptr);
    assert(t->state == TrainState::CANCELLED);
    reportPass(13, "Cancel a waiting train and remove safely from Min-Heap");
}

// 14. Cancel an assigned train and release platform
void test14_cancelAssignedTrain() {
    TrainManager tm(2);
    std::string err, msg;
    tm.registerIncomingTrain(1001, "T1", "A", "B", "06:00", "06:30", 2, err);
    tm.registerIncomingTrain(1002, "T2", "A", "B", "06:15", "06:45", 2, err);

    int t, p;
    tm.allocateNextTrain(t, p, msg); // 1001 assigned to Plat 1
    assert(tm.getOccupiedPlatformCount() == 1);

    bool ok = tm.cancelTrain(1001, msg);
    assert(ok == true);

    const Train* cancelled = tm.findTrain(1001);
    assert(cancelled->state == TrainState::CANCELLED);
    // Plat 1 freed and auto-assigned to 1002!
    const Train* nextTrain = tm.findTrain(1002);
    assert(nextTrain->state == TrainState::ASSIGNED);
    assert(nextTrain->assignedPlatform == 1);
    reportPass(14, "Cancel an assigned train, vacate platform, and auto-dispatch next");
}

// 15. Reject duplicate train numbers
void test15_rejectDuplicateTrainNumber() {
    TrainManager tm(3);
    std::string err;
    bool ok1 = tm.registerIncomingTrain(12345, "First Registration", "A", "B", "08:00", "08:30", 3, err);
    assert(ok1 == true);

    bool ok2 = tm.registerIncomingTrain(12345, "Duplicate Registration", "C", "D", "09:00", "09:30", 2, err);
    assert(ok2 == false);
    assert(tm.getTotalRegistered() == 1);
    reportPass(15, "Reject duplicate train numbers on registration");
}

// 16. Reject invalid input (invalid time, invalid priority, invalid train number)
void test16_rejectInvalidInput() {
    TrainManager tm(3);
    std::string err;

    // Invalid train number (< 1000)
    assert(tm.registerIncomingTrain(99, "Invalid Num", "A", "B", "08:00", "08:30", 3, err) == false);

    // Invalid time (hours > 23)
    assert(tm.registerIncomingTrain(12345, "Bad Time", "A", "B", "25:00", "08:30", 3, err) == false);

    // Invalid time (minutes > 59)
    assert(tm.registerIncomingTrain(12345, "Bad Time", "A", "B", "12:75", "08:30", 3, err) == false);

    // Invalid priority (> 5 or < 1)
    assert(tm.registerIncomingTrain(12345, "Bad Priority", "A", "B", "08:00", "08:30", 9, err) == false);
    assert(tm.registerIncomingTrain(12345, "Bad Priority", "A", "B", "08:00", "08:30", 0, err) == false);

    reportPass(16, "Reject invalid input (time, priority, train number)");
}

// 17. Handle empty heap operations
void test17_handleEmptyHeap() {
    MinHeap heap;
    assert(heap.isEmpty() == true);
    assert(heap.size() == 0);
    assert(heap.peek() == nullptr);
    assert(heap.extractMin() == nullptr);

    TrainManager tm(3);
    int t, p;
    std::string msg;
    bool ok = tm.allocateNextTrain(t, p, msg);
    assert(ok == false);
    assert(t == -1);
    reportPass(17, "Handle empty heap operations safely (peek, extractMin, allocation)");
}

// 18. Handle full capacity condition
void test18_handleFullCapacity() {
    MinHeap heap;
    Train dummyTrains[MinHeap::MAX_HEAP_CAPACITY + 5];

    for (int i = 0; i < MinHeap::MAX_HEAP_CAPACITY; ++i) {
        dummyTrains[i].trainNumber = 1000 + i;
        dummyTrains[i].priorityLevel = 3;
        dummyTrains[i].arrivalMinutes = 100 + i;
        bool inserted = heap.insert(&dummyTrains[i]);
        assert(inserted == true);
    }

    assert(heap.isFull() == true);
    assert(heap.size() == MinHeap::MAX_HEAP_CAPACITY);

    // Attempt insert on full heap
    dummyTrains[MinHeap::MAX_HEAP_CAPACITY].trainNumber = 9999;
    bool overflowOk = heap.insert(&dummyTrains[MinHeap::MAX_HEAP_CAPACITY]);
    assert(overflowOk == false);
    reportPass(18, "Handle full capacity bounds enforcement safely");
}

int main() {
    std::cout << "\n========================================================\n";
    std::cout << "  RUNNING COMPLETE 18-SCENARIO AUTOMATED TEST SUITE    \n";
    std::cout << "  Railway Platform Allocation & Scheduling System      \n";
    std::cout << "========================================================\n\n";

    test01_insertFirstTrain();
    test02_insertSeveralTrains();
    test03_checkMinHeapOrdering();
    test04_extractHighestPriorityTrain();
    test05_handleEqualPriorities();
    test06_allocateMultiplePlatforms();
    test07_attemptAllocationWhenFull();
    test08_departTrainReleasePlatform();
    test09_autoAllocateNextWaitingTrain();
    test10_updateWaitingTrainDelay();
    test11_searchExistingTrain();
    test12_searchNonexistentTrain();
    test13_cancelWaitingTrain();
    test14_cancelAssignedTrain();
    test15_rejectDuplicateTrainNumber();
    test16_rejectInvalidInput();
    test17_handleEmptyHeap();
    test18_handleFullCapacity();

    std::cout << "\n========================================================\n";
    std::cout << "  TEST SUMMARY: " << testsPassed << " / " << totalTests << " TESTS PASSED (100% SUCCESS)\n";
    std::cout << "========================================================\n\n";

    return (testsPassed == totalTests) ? 0 : 1;
}
