#include "TrainManager.h"
#include "Utilities.h"
#include <iostream>
#include <iomanip>

TrainManager::TrainManager(int numPlatforms)
    : totalRegisteredTrains(0),
      platformManager(numPlatforms) {}

bool TrainManager::registerIncomingTrain(int trainNo, const std::string& name,
                                        const std::string& src, const std::string& dest,
                                        const std::string& arrTime, const std::string& depTime,
                                        int priority, std::string& errorMsg) {
    if (totalRegisteredTrains >= MAX_REGISTRY_CAPACITY) {
        errorMsg = "Master train registry is at maximum capacity (" + std::to_string(MAX_REGISTRY_CAPACITY) + ").";
        return false;
    }

    if (waitingQueue.isFull()) {
        errorMsg = "Min-Heap waiting queue is full. Cannot accept more incoming trains.";
        return false;
    }

    if (!Utils::isValidTrainNumber(trainNo)) {
        errorMsg = "Invalid train number. Must be between 1000 and 99999.";
        return false;
    }

    if (findTrain(trainNo) != nullptr) {
        errorMsg = "Duplicate train number detected. Train #" + std::to_string(trainNo) + " already registered.";
        return false;
    }

    if (name.empty()) {
        errorMsg = "Train name cannot be empty.";
        return false;
    }

    if (!Utils::isValidTimeFormat(arrTime)) {
        errorMsg = "Invalid scheduled arrival time. Must follow HH:MM (24-hour) format.";
        return false;
    }

    if (!Utils::isValidTimeFormat(depTime)) {
        errorMsg = "Invalid expected departure time. Must follow HH:MM (24-hour) format.";
        return false;
    }

    if (!Utils::isValidPriority(priority)) {
        errorMsg = "Invalid priority level. Must be between 1 (Highest) and 5 (Lowest).";
        return false;
    }

    int arrMin = Utils::timeToMinutes(arrTime);
    int depMin = Utils::timeToMinutes(depTime);

    // If departure time is earlier than arrival time on same day, treat departure as next day (+ 1440 mins)
    if (depMin < arrMin) {
        depMin += 1440;
    }

    // Insert into master registry
    int idx = totalRegisteredTrains;
    registry[idx] = Train(trainNo, name, src, dest, arrTime, depTime, arrMin, depMin, priority);

    // Enqueue pointer into Min-Heap
    bool inserted = waitingQueue.insert(&registry[idx]);
    if (!inserted) {
        errorMsg = "Failed to insert train into Min-Heap.";
        return false;
    }

    totalRegisteredTrains++;
    return true;
}

bool TrainManager::allocateNextTrain(int& allocatedTrainNo, int& allocatedPlatformNo, std::string& message) {
    if (waitingQueue.isEmpty()) {
        message = "No trains waiting in the priority queue.";
        allocatedTrainNo = -1;
        allocatedPlatformNo = -1;
        return false;
    }

    int availPlatform = platformManager.findAvailablePlatform();
    if (availPlatform == -1) {
        message = "All platforms currently occupied! Waiting for a berthed train to depart.";
        allocatedTrainNo = -1;
        allocatedPlatformNo = -1;
        return false;
    }

    // Extract minimum priority element from the heap
    Train* train = waitingQueue.extractMin();
    if (train == nullptr) {
        message = "Unexpected error: Null train extracted from heap.";
        return false;
    }

    // Assign to physical platform
    bool assigned = platformManager.allocatePlatform(availPlatform, *train, train->scheduledArrivalTime);
    if (!assigned) {
        // Rollback heap extraction if allocation failed
        waitingQueue.insert(train);
        message = "Failed to berth train on Platform " + std::to_string(availPlatform) + ".";
        return false;
    }

    train->state = TrainState::ASSIGNED;
    train->assignedPlatform = availPlatform;
    train->actualArrivalTime = train->scheduledArrivalTime;

    allocatedTrainNo = train->trainNumber;
    allocatedPlatformNo = availPlatform;
    message = "Train #" + std::to_string(train->trainNumber) + " (" + train->trainName +
              ") allocated to Platform " + std::to_string(availPlatform) +
              " [Priority: " + std::to_string(train->priorityLevel) +
              ", Arrival: " + train->scheduledArrivalTime + "].";
    return true;
}

bool TrainManager::updateTrainDelay(int trainNo, int delayMinutes, int newPriority, std::string& message) {
    Train* train = findTrainMutable(trainNo);
    if (train == nullptr) {
        message = "Train #" + std::to_string(trainNo) + " not found in registry.";
        return false;
    }

    if (train->state == TrainState::DEPARTED) {
        message = "Cannot update delay: Train #" + std::to_string(trainNo) + " has already departed.";
        return false;
    }

    if (train->state == TrainState::CANCELLED) {
        message = "Cannot update delay: Train #" + std::to_string(trainNo) + " has been cancelled.";
        return false;
    }

    if (delayMinutes < 0) {
        message = "Delay minutes must be non-negative.";
        return false;
    }

    if (train->state == TrainState::WAITING) {
        train->delayMinutes += delayMinutes;
        train->arrivalMinutes += delayMinutes;
        train->departureMinutes += delayMinutes;
        train->scheduledArrivalTime = Utils::minutesToTime(train->arrivalMinutes);
        train->expectedDepartureTime = Utils::minutesToTime(train->departureMinutes);

        if (newPriority >= 1 && newPriority <= 5) {
            train->priorityLevel = newPriority;
        }

        train->scheduleVersion++;

        // Restore Min-Heap invariant using position tracking
        if (train->heapIndex >= 0) {
            waitingQueue.updatePriority(train->heapIndex);
        }

        message = "Waiting Train #" + std::to_string(trainNo) + " delayed by " +
                  std::to_string(delayMinutes) + " mins. New Arrival: " + train->scheduledArrivalTime +
                  ", Departure: " + train->expectedDepartureTime +
                  ". Min-Heap reordered successfully.";
        return true;
    }

    if (train->state == TrainState::ASSIGNED) {
        train->delayMinutes += delayMinutes;
        train->departureMinutes += delayMinutes;
        train->expectedDepartureTime = Utils::minutesToTime(train->departureMinutes);

        platformManager.updateDepartureTime(train->assignedPlatform, train->expectedDepartureTime);

        message = "Berthed Train #" + std::to_string(trainNo) + " on Platform " +
                  std::to_string(train->assignedPlatform) + " delayed by " + std::to_string(delayMinutes) +
                  " mins. Updated Departure: " + train->expectedDepartureTime +
                  ". Platform occupancy extended.";
        return true;
    }

    message = "Unknown train state.";
    return false;
}

bool TrainManager::departTrain(int trainNo, int& freedPlatformNo, int& nextAllocatedTrainNo,
                               int& nextPlatformNo, std::string& message) {
    Train* train = findTrainMutable(trainNo);
    if (train == nullptr) {
        message = "Train #" + std::to_string(trainNo) + " not found in registry.";
        return false;
    }

    if (train->state != TrainState::ASSIGNED) {
        message = "Cannot depart train: Train #" + std::to_string(trainNo) +
                  " is not currently assigned to any platform (Status: " + train->getStateString() + ").";
        return false;
    }

    freedPlatformNo = train->assignedPlatform;
    platformManager.releasePlatform(freedPlatformNo);

    train->state = TrainState::DEPARTED;
    train->assignedPlatform = -1;

    // Check automatic platform allocation for next eligible waiting train
    if (!waitingQueue.isEmpty()) {
        Train* nextTrain = waitingQueue.extractMin();
        platformManager.allocatePlatform(freedPlatformNo, *nextTrain, nextTrain->scheduledArrivalTime);

        nextTrain->state = TrainState::ASSIGNED;
        nextTrain->assignedPlatform = freedPlatformNo;
        nextTrain->actualArrivalTime = nextTrain->scheduledArrivalTime;

        nextAllocatedTrainNo = nextTrain->trainNumber;
        nextPlatformNo = freedPlatformNo;

        message = "Train #" + std::to_string(trainNo) + " successfully departed. Platform " +
                  std::to_string(freedPlatformNo) + " released.\n  [AUTO-DISPATCH] Platform " +
                  std::to_string(freedPlatformNo) + " immediately allocated to waiting Train #" +
                  std::to_string(nextAllocatedTrainNo) + " (" + nextTrain->trainName +
                  ") [Priority: " + std::to_string(nextTrain->priorityLevel) + "].";
    } else {
        nextAllocatedTrainNo = -1;
        nextPlatformNo = -1;
        message = "Train #" + std::to_string(trainNo) + " successfully departed. Platform " +
                  std::to_string(freedPlatformNo) + " is now VACANT (Waiting queue empty).";
    }

    return true;
}

bool TrainManager::cancelTrain(int trainNo, std::string& message) {
    Train* train = findTrainMutable(trainNo);
    if (train == nullptr) {
        message = "Train #" + std::to_string(trainNo) + " not found in registry.";
        return false;
    }

    if (train->state == TrainState::DEPARTED) {
        message = "Cannot cancel train: Train #" + std::to_string(trainNo) + " has already departed.";
        return false;
    }

    if (train->state == TrainState::CANCELLED) {
        message = "Train #" + std::to_string(trainNo) + " is already marked CANCELLED.";
        return false;
    }

    if (train->state == TrainState::WAITING) {
        if (train->heapIndex >= 0) {
            waitingQueue.removeAt(train->heapIndex);
        }
        train->state = TrainState::CANCELLED;
        message = "Waiting Train #" + std::to_string(trainNo) + " cancelled and removed from Min-Heap.";
        return true;
    }

    if (train->state == TrainState::ASSIGNED) {
        int freedPlat = train->assignedPlatform;
        platformManager.releasePlatform(freedPlat);
        train->state = TrainState::CANCELLED;
        train->assignedPlatform = -1;

        if (!waitingQueue.isEmpty()) {
            Train* nextTrain = waitingQueue.extractMin();
            platformManager.allocatePlatform(freedPlat, *nextTrain, nextTrain->scheduledArrivalTime);

            nextTrain->state = TrainState::ASSIGNED;
            nextTrain->assignedPlatform = freedPlat;
            nextTrain->actualArrivalTime = nextTrain->scheduledArrivalTime;

            message = "Assigned Train #" + std::to_string(trainNo) + " cancelled. Platform " +
                      std::to_string(freedPlat) + " released.\n  [AUTO-DISPATCH] Reallocated Platform " +
                      std::to_string(freedPlat) + " to waiting Train #" +
                      std::to_string(nextTrain->trainNumber) + " (" + nextTrain->trainName + ").";
        } else {
            message = "Assigned Train #" + std::to_string(trainNo) + " cancelled. Platform " +
                      std::to_string(freedPlat) + " is now VACANT.";
        }
        return true;
    }

    message = "Unknown train state encountered.";
    return false;
}

const Train* TrainManager::findTrain(int trainNo) const {
    for (int i = 0; i < totalRegisteredTrains; ++i) {
        if (registry[i].trainNumber == trainNo) {
            return &registry[i];
        }
    }
    return nullptr;
}

Train* TrainManager::findTrainMutable(int trainNo) {
    for (int i = 0; i < totalRegisteredTrains; ++i) {
        if (registry[i].trainNumber == trainNo) {
            return &registry[i];
        }
    }
    return nullptr;
}

void TrainManager::displayAllTrains() const {
    if (totalRegisteredTrains == 0) {
        std::cout << "  [INFO] No trains registered in the system.\n";
        return;
    }

    std::cout << "\n=== MASTER TRAIN REGISTRY (" << totalRegisteredTrains << " Total Trains) ===\n\n";
    std::cout << std::left
              << std::setw(10) << "Train No"
              << std::setw(24) << "Name"
              << std::setw(14) << "Route"
              << std::setw(10) << "Arr Time"
              << std::setw(10) << "Dep Time"
              << std::setw(18) << "Priority"
              << std::setw(12) << "Status"
              << std::setw(10) << "Platform"
              << std::setw(8)  << "Delay"
              << "\n";
    Utils::printDivider('-', 106);

    for (int i = 0; i < totalRegisteredTrains; ++i) {
        const Train& t = registry[i];
        std::string route = t.source.substr(0, 5) + "->" + t.destination.substr(0, 5);
        std::string plat = (t.assignedPlatform != -1) ? "Plat " + std::to_string(t.assignedPlatform) : "---";

        std::cout << std::left
                  << std::setw(10) << t.trainNumber
                  << std::setw(24) << (t.trainName.length() > 22 ? t.trainName.substr(0, 20) + ".." : t.trainName)
                  << std::setw(14) << route
                  << std::setw(10) << t.scheduledArrivalTime
                  << std::setw(10) << t.expectedDepartureTime
                  << std::setw(18) << t.getPriorityString()
                  << std::setw(12) << t.getStateString()
                  << std::setw(10) << plat
                  << std::setw(8)  << (std::to_string(t.delayMinutes) + "m")
                  << "\n";
    }
    Utils::printDivider('-', 106);
}

void TrainManager::displayWaitingTrains() const {
    if (waitingQueue.isEmpty()) {
        std::cout << "  [INFO] No trains currently waiting in the priority queue.\n";
        return;
    }

    std::cout << "\n=== WAITING TRAINS (Prioritized by Min-Heap) ===\n";
    std::cout << "Scheduling Order: Higher Priority Level -> Earlier Arrival Time -> Lower Train Number\n\n";

    std::cout << std::left
              << std::setw(8)  << "Queue"
              << std::setw(10) << "Train No"
              << std::setw(24) << "Train Name"
              << std::setw(14) << "Route"
              << std::setw(18) << "Priority"
              << std::setw(12) << "Arr Time"
              << std::setw(12) << "Dep Time"
              << "\n";
    Utils::printDivider('-', 98);

    for (int i = 0; i < waitingQueue.size(); ++i) {
        const Train* t = waitingQueue.getAt(i);
        if (t != nullptr) {
            std::string route = t->source.substr(0, 5) + "->" + t->destination.substr(0, 5);
            std::cout << std::left
                      << std::setw(8)  << ("#" + std::to_string(i + 1))
                      << std::setw(10) << t->trainNumber
                      << std::setw(24) << (t->trainName.length() > 22 ? t->trainName.substr(0, 20) + ".." : t->trainName)
                      << std::setw(14) << route
                      << std::setw(18) << t->getPriorityString()
                      << std::setw(12) << t->scheduledArrivalTime
                      << std::setw(12) << t->expectedDepartureTime
                      << "\n";
        }
    }
    Utils::printDivider('-', 98);
}

void TrainManager::displayAssignedTrains() const {
    int count = 0;
    std::cout << "\n=== CURRENTLY ASSIGNED TRAINS ON PLATFORMS ===\n\n";
    std::cout << std::left
              << std::setw(12) << "Platform"
              << std::setw(10) << "Train No"
              << std::setw(24) << "Train Name"
              << std::setw(18) << "Priority"
              << std::setw(14) << "Arr Time"
              << std::setw(14) << "Exp Departure"
              << "\n";
    Utils::printDivider('-', 92);

    for (int i = 0; i < totalRegisteredTrains; ++i) {
        const Train& t = registry[i];
        if (t.state == TrainState::ASSIGNED) {
            count++;
            std::cout << std::left
                      << std::setw(12) << ("Platform " + std::to_string(t.assignedPlatform))
                      << std::setw(10) << t.trainNumber
                      << std::setw(24) << (t.trainName.length() > 22 ? t.trainName.substr(0, 20) + ".." : t.trainName)
                      << std::setw(18) << t.getPriorityString()
                      << std::setw(14) << t.actualArrivalTime
                      << std::setw(14) << t.expectedDepartureTime
                      << "\n";
        }
    }

    if (count == 0) {
        std::cout << "  [INFO] No trains currently occupying platforms.\n";
    }
    Utils::printDivider('-', 92);
}

void TrainManager::displayDepartedTrains() const {
    int count = 0;
    std::cout << "\n=== HISTORICAL RECORD: DEPARTED TRAINS ===\n\n";
    std::cout << std::left
              << std::setw(10) << "Train No"
              << std::setw(24) << "Train Name"
              << std::setw(14) << "Route"
              << std::setw(12) << "Arr Time"
              << std::setw(12) << "Dep Time"
              << std::setw(10) << "Delay"
              << std::setw(12) << "Status"
              << "\n";
    Utils::printDivider('-', 94);

    for (int i = 0; i < totalRegisteredTrains; ++i) {
        const Train& t = registry[i];
        if (t.state == TrainState::DEPARTED) {
            count++;
            std::string route = t.source.substr(0, 5) + "->" + t.destination.substr(0, 5);
            std::cout << std::left
                      << std::setw(10) << t.trainNumber
                      << std::setw(24) << (t.trainName.length() > 22 ? t.trainName.substr(0, 20) + ".." : t.trainName)
                      << std::setw(14) << route
                      << std::setw(12) << t.scheduledArrivalTime
                      << std::setw(12) << t.expectedDepartureTime
                      << std::setw(10) << (std::to_string(t.delayMinutes) + "m")
                      << std::setw(12) << t.getStateString()
                      << "\n";
        }
    }

    if (count == 0) {
        std::cout << "  [INFO] No trains have departed yet.\n";
    }
    Utils::printDivider('-', 94);
}

void TrainManager::displaySchedulingReport() const {
    std::cout << "\n========================================================================================\n";
    std::cout << "                 COMPREHENSIVE RAILWAY STATION SCHEDULING REPORT                        \n";
    std::cout << "========================================================================================\n";

    int waitingCount = 0;
    int assignedCount = 0;
    int departedCount = 0;
    int cancelledCount = 0;

    for (int i = 0; i < totalRegisteredTrains; ++i) {
        switch (registry[i].state) {
            case TrainState::WAITING:   waitingCount++; break;
            case TrainState::ASSIGNED:  assignedCount++; break;
            case TrainState::DEPARTED:  departedCount++; break;
            case TrainState::CANCELLED: cancelledCount++; break;
        }
    }

    std::cout << "\n[1] SYSTEM SUMMARY METRICS\n";
    std::cout << "  - Total Registered Trains  : " << totalRegisteredTrains << "\n";
    std::cout << "  - Trains Waiting in Queue  : " << waitingCount << "\n";
    std::cout << "  - Trains Berthed on Plat.  : " << assignedCount << "\n";
    std::cout << "  - Successfully Departed    : " << departedCount << "\n";
    std::cout << "  - Cancelled Trains         : " << cancelledCount << "\n";
    std::cout << "  - Total Station Platforms  : " << platformManager.getTotalPlatforms() << "\n";
    std::cout << "  - Available Platforms      : " << platformManager.getAvailableCount() << "\n";
    std::cout << "  - Occupied Platforms       : " << platformManager.getOccupiedCount() << "\n";

    std::cout << "\n[2] CURRENT PLATFORM STATUS\n";
    platformManager.displayPlatformStatus();

    std::cout << "\n[3] NEXT IN QUEUE FOR ALLOCATION\n";
    const Train* peekTrain = waitingQueue.peek();
    if (peekTrain != nullptr) {
        std::cout << "  Root Train #" << peekTrain->trainNumber << " (" << peekTrain->trainName << ")\n"
                  << "  Priority: " << peekTrain->getPriorityString() << "\n"
                  << "  Scheduled Arrival: " << peekTrain->scheduledArrivalTime
                  << " | Expected Departure: " << peekTrain->expectedDepartureTime << "\n";
    } else {
        std::cout << "  Waiting queue is currently empty.\n";
    }

    std::cout << "\n========================================================================================\n";
}

void TrainManager::displayHeap() const {
    waitingQueue.displayHeap();
    waitingQueue.displayTreeStructure();
}

void TrainManager::displayPlatformStatus() const {
    platformManager.displayPlatformStatus();
}

void TrainManager::seedSampleData() {
    std::string err;
    // 1. Emergency/Relief Train (Priority 1)
    registerIncomingTrain(11001, "Medical Relief Special", "New Delhi", "Kanpur", "07:30", "07:50", 1, err);

    // 2. Rajdhani Express (Priority 2)
    registerIncomingTrain(12301, "Howrah Rajdhani Exp", "Howrah", "New Delhi", "06:30", "06:50", 2, err);

    // 3. Vande Bharat Express (Priority 2)
    registerIncomingTrain(22436, "Vande Bharat Express", "Varanasi", "New Delhi", "06:15", "06:35", 2, err);

    // 4. Shatabdi Express (Priority 2)
    registerIncomingTrain(12002, "Bhopal Shatabdi Exp", "Bhopal", "New Delhi", "07:15", "07:40", 2, err);

    // 5. Mail / Express (Priority 3)
    registerIncomingTrain(12616, "Grand Trunk Express", "Chennai", "New Delhi", "08:00", "08:30", 3, err);

    // 6. Passenger / Local (Priority 4)
    registerIncomingTrain(64551, "Ghaziabad Delhi EMU", "Ghaziabad", "Old Delhi", "08:15", "08:45", 4, err);

    // 7. Freight / Container (Priority 5)
    registerIncomingTrain(90012, "Tughlakabad Container", "Mumbai Port", "Tughlakabad", "05:45", "06:45", 5, err);
}
