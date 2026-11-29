#include "TrainManager.h"
#include "Utilities.h"
#include <iostream>
#include <iomanip>
#include <string>

void displayMainMenu() {
    std::cout << "\n========================================\n";
    std::cout << " RAILWAY PLATFORM ALLOCATION SYSTEM    \n";
    std::cout << "========================================\n";
    std::cout << "1. Add Incoming Train\n";
    std::cout << "2. Allocate Platform\n";
    std::cout << "3. View All Trains\n";
    std::cout << "4. View Waiting Trains\n";
    std::cout << "5. View Platform Status\n";
    std::cout << "6. Update Train Delay\n";
    std::cout << "7. Mark Train as Departed\n";
    std::cout << "8. Cancel Train\n";
    std::cout << "9. Search Train\n";
    std::cout << "10. Display Min-Heap\n";
    std::cout << "11. Scheduling Report\n";
    std::cout << "12. Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Enter your choice: ";
}

void handleAddTrain(TrainManager& manager) {
    Utils::printHeader("ADD NEW INCOMING TRAIN");

    int trainNo = Utils::getValidatedInt("Enter Train Number (1000 - 99999): ", 1000, 99999);

    if (manager.findTrain(trainNo) != nullptr) {
        std::cout << "\n  [REJECTED] Train #" << trainNo << " is already registered in the system!\n";
        Utils::pausePrompt();
        return;
    }

    std::string name = Utils::getNonEmptyString("Enter Train Name: ");
    std::string src = Utils::getNonEmptyString("Enter Source Station: ");
    std::string dest = Utils::getNonEmptyString("Enter Destination Station: ");
    std::string arrTime = Utils::getValidatedTimeString("Enter Scheduled Arrival Time (HH:MM, 24-hr): ");
    std::string depTime = Utils::getValidatedTimeString("Enter Expected Departure Time (HH:MM, 24-hr): ");

    std::cout << "\nPriority Levels:\n";
    std::cout << "  1: Emergency / VIP / Medical Relief (Highest Priority)\n";
    std::cout << "  2: Superfast Express / Rajdhani / Vande Bharat\n";
    std::cout << "  3: Express / Mail\n";
    std::cout << "  4: Passenger / Ordinary Local\n";
    std::cout << "  5: Freight / Goods Train (Lowest Priority)\n";
    int priority = Utils::getValidatedInt("Enter Priority Level (1 - 5): ", 1, 5);

    std::string errMsg;
    bool success = manager.registerIncomingTrain(trainNo, name, src, dest, arrTime, depTime, priority, errMsg);

    if (success) {
        std::cout << "\n  [SUCCESS] Train #" << trainNo << " (" << name << ") registered successfully!\n";
        std::cout << "            Positioned in Min-Heap priority queue for automatic platform allocation.\n";
    } else {
        std::cout << "\n  [FAILURE] Registration failed: " << errMsg << "\n";
    }
    Utils::pausePrompt();
}

void handleAllocatePlatform(TrainManager& manager) {
    Utils::printHeader("AUTOMATIC PLATFORM ALLOCATION");

    int allocTrainNo = -1;
    int allocPlatNo = -1;
    std::string msg;

    bool success = manager.allocateNextTrain(allocTrainNo, allocPlatNo, msg);

    if (success) {
        std::cout << "  [ALLOCATION SUCCESSFUL]\n";
        std::cout << "  " << msg << "\n\n";
        manager.displayPlatformStatus();
    } else {
        std::cout << "  [ALLOCATION HALTED]\n";
        std::cout << "  Reason: " << msg << "\n";
    }
    Utils::pausePrompt();
}

void handleUpdateDelay(TrainManager& manager) {
    Utils::printHeader("UPDATE TRAIN DELAY");

    int trainNo = Utils::getValidatedInt("Enter Train Number: ", 1000, 99999);
    const Train* train = manager.findTrain(trainNo);

    if (train == nullptr) {
        std::cout << "\n  [ERROR] Train #" << trainNo << " not found in the master registry.\n";
        Utils::pausePrompt();
        return;
    }

    std::cout << "\nCurrent Details for Train #" << trainNo << " (" << train->trainName << "):\n";
    std::cout << "  - State             : " << train->getStateString() << "\n";
    std::cout << "  - Priority          : " << train->getPriorityString() << "\n";
    std::cout << "  - Scheduled Arrival : " << train->scheduledArrivalTime << "\n";
    std::cout << "  - Exp. Departure    : " << train->expectedDepartureTime << "\n";
    std::cout << "  - Current Delay     : " << train->delayMinutes << " mins\n";
    if (train->assignedPlatform != -1) {
        std::cout << "  - Berthed Platform  : Platform " << train->assignedPlatform << "\n";
    }

    int delay = Utils::getValidatedInt("\nEnter Additional Delay in Minutes (0 - 720): ", 0, 720);

    std::cout << "Update Priority Level? (Enter 1-5, or 0 to keep current [" << train->priorityLevel << "]): ";
    int newPriority = Utils::getValidatedInt("", 0, 5);
    if (newPriority == 0) newPriority = -1;

    std::string msg;
    bool success = manager.updateTrainDelay(trainNo, delay, newPriority, msg);

    if (success) {
        std::cout << "\n  [SUCCESS] " << msg << "\n";
    } else {
        std::cout << "\n  [ERROR] Update failed: " << msg << "\n";
    }
    Utils::pausePrompt();
}

void handleDepartTrain(TrainManager& manager) {
    Utils::printHeader("MARK TRAIN AS DEPARTED");

    manager.displayAssignedTrains();

    int trainNo = Utils::getValidatedInt("\nEnter Departing Train Number: ", 1000, 99999);
    int freedPlat = -1;
    int nextTrain = -1;
    int nextPlat = -1;
    std::string msg;

    bool success = manager.departTrain(trainNo, freedPlat, nextTrain, nextPlat, msg);

    if (success) {
        std::cout << "\n  [DEPARTURE CONFIRMED]\n";
        std::cout << "  " << msg << "\n";
    } else {
        std::cout << "\n  [ERROR] Departure failed: " << msg << "\n";
    }
    Utils::pausePrompt();
}

void handleCancelTrain(TrainManager& manager) {
    Utils::printHeader("CANCEL TRAIN");

    int trainNo = Utils::getValidatedInt("Enter Train Number to Cancel: ", 1000, 99999);
    std::string msg;

    bool success = manager.cancelTrain(trainNo, msg);

    if (success) {
        std::cout << "\n  [CANCELLED] " << msg << "\n";
    } else {
        std::cout << "\n  [ERROR] Cancellation failed: " << msg << "\n";
    }
    Utils::pausePrompt();
}

void handleSearchTrain(TrainManager& manager) {
    Utils::printHeader("SEARCH TRAIN BY NUMBER");

    int trainNo = Utils::getValidatedInt("Enter Train Number: ", 1000, 99999);
    const Train* t = manager.findTrain(trainNo);

    if (t == nullptr) {
        std::cout << "\n  [NOT FOUND] No record found for Train #" << trainNo << ".\n";
    } else {
        std::cout << "\n================ TRAIN SPECIFICATION CARD ================\n";
        std::cout << "  Train Number        : " << t->trainNumber << "\n";
        std::cout << "  Train Name          : " << t->trainName << "\n";
        std::cout << "  Source Station      : " << t->source << "\n";
        std::cout << "  Destination Station : " << t->destination << "\n";
        std::cout << "  Priority Level      : " << t->getPriorityString() << "\n";
        std::cout << "  Scheduled Arrival   : " << t->scheduledArrivalTime << " (" << t->arrivalMinutes << " min from 00:00)\n";
        std::cout << "  Expected Departure  : " << t->expectedDepartureTime << " (" << t->departureMinutes << " min from 00:00)\n";
        std::cout << "  Current Status      : " << t->getStateString() << "\n";
        std::cout << "  Assigned Platform   : " << (t->assignedPlatform != -1 ? "Platform " + std::to_string(t->assignedPlatform) : "Not Berthed") << "\n";
        std::cout << "  Cumulative Delay    : " << t->delayMinutes << " minutes\n";
        std::cout << "  Min-Heap Index      : " << (t->heapIndex != -1 ? "[" + std::to_string(t->heapIndex) + "]" : "Not in Heap") << "\n";
        std::cout << "  Schedule Version    : v" << t->scheduleVersion << "\n";
        std::cout << "==========================================================\n";
    }
    Utils::pausePrompt();
}

int main() {
    TrainManager manager(5); // 5 physical station platforms

    std::cout << "\n";
    Utils::printDivider('=', 80);
    std::cout << "      WELCOME TO RAILWAY PLATFORM ALLOCATION & SCHEDULING SYSTEM\n";
    std::cout << "             College DSA Capstone Project (C++17)\n";
    std::cout << "   Core Engine: Manual Min-Heap (Priority Queue) & Station Manager\n";
    Utils::printDivider('=', 80);

    std::cout << "\nWould you like to pre-load realistic Indian Railway sample trains? (y/n): ";
    std::string choice;
    std::getline(std::cin, choice);
    if (!choice.empty() && (choice[0] == 'y' || choice[0] == 'Y')) {
        manager.seedSampleData();
        std::cout << "  [SUCCESS] 7 sample trains pre-loaded into Min-Heap across all priority classes!\n";
    }

    bool running = true;
    while (running) {
        displayMainMenu();

        std::string input;
        std::getline(std::cin, input);
        input = Utils::trim(input);

        int option = 0;
        try {
            option = std::stoi(input);
        } catch (...) {
            option = -1;
        }

        switch (option) {
            case 1:
                handleAddTrain(manager);
                break;
            case 2:
                handleAllocatePlatform(manager);
                break;
            case 3:
                Utils::printHeader("VIEW ALL REGISTERED TRAINS");
                manager.displayAllTrains();
                Utils::pausePrompt();
                break;
            case 4:
                Utils::printHeader("VIEW WAITING TRAINS (MIN-HEAP QUEUE)");
                manager.displayWaitingTrains();
                Utils::pausePrompt();
                break;
            case 5:
                Utils::printHeader("VIEW PLATFORM STATUS");
                manager.displayPlatformStatus();
                Utils::pausePrompt();
                break;
            case 6:
                handleUpdateDelay(manager);
                break;
            case 7:
                handleDepartTrain(manager);
                break;
            case 8:
                handleCancelTrain(manager);
                break;
            case 9:
                handleSearchTrain(manager);
                break;
            case 10:
                Utils::printHeader("CUSTOM MIN-HEAP PRIORITY QUEUE INSPECTOR");
                manager.displayHeap();
                Utils::pausePrompt();
                break;
            case 11:
                manager.displaySchedulingReport();
                Utils::pausePrompt();
                break;
            case 12:
                std::cout << "\nExiting Railway Platform Allocation System. Goodbye!\n\n";
                running = false;
                break;
            default:
                std::cout << "\n  [ERROR] Invalid choice (" << input << "). Please select a number between 1 and 12.\n";
                Utils::pausePrompt();
                break;
        }
    }

    return 0;
}
