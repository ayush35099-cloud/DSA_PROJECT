#ifndef TRAINMANAGER_H
#define TRAINMANAGER_H

#include "Train.h"
#include "MinHeap.h"
#include "PlatformManager.h"
#include <string>

/**
 * @brief Master system controller orchestrating train registration, priority queue scheduling,
 * platform allocation, delay handling, departures, and reporting.
 *
 * Maintains a master TrainRegistry (fixed array) to ensure no train records are lost upon heap extraction.
 */
class TrainManager {
public:
    static const int MAX_REGISTRY_CAPACITY = 200;

private:
    Train registry[MAX_REGISTRY_CAPACITY];  ///< Master fixed-capacity train registry
    int totalRegisteredTrains;              ///< Count of trains currently registered
    MinHeap waitingQueue;                   ///< Custom Min-Heap priority queue of waiting trains
    PlatformManager platformManager;        ///< Physical platform manager

public:
    /**
     * @brief Initializes TrainManager with specified platform count.
     */
    explicit TrainManager(int numPlatforms = 5);

    /**
     * @brief Registers an incoming train and enqueues it in the Min-Heap.
     * @return true if successfully registered and enqueued, false on validation error.
     */
    bool registerIncomingTrain(int trainNo, const std::string& name, const std::string& src,
                               const std::string& dest, const std::string& arrTime,
                               const std::string& depTime, int priority, std::string& errorMsg);

    /**
     * @brief Allocates the highest priority waiting train to the next available platform.
     * @param allocatedTrainNo Output parameter for the allocated train number.
     * @param allocatedPlatformNo Output parameter for the platform assigned.
     * @param message Output informational message.
     * @return true if allocated successfully, false if queue is empty or no platforms free.
     */
    bool allocateNextTrain(int& allocatedTrainNo, int& allocatedPlatformNo, std::string& message);

    /**
     * @brief Updates delay for a train, adjusting heap priority if waiting, or platform departure if assigned.
     * @param trainNo Train number to update.
     * @param delayMinutes Positive minutes of delay to add.
     * @param newPriority Updated priority (1-5), or -1 to retain existing priority.
     * @param message Output status message.
     * @return true if updated, false on error.
     */
    bool updateTrainDelay(int trainNo, int delayMinutes, int newPriority, std::string& message);

    /**
     * @brief Marks an assigned train as departed, releases its platform, and auto-dispatches next waiting train.
     * @param trainNo Train number departing.
     * @param freedPlatformNo Output: platform number released.
     * @param nextAllocatedTrainNo Output: train number auto-assigned to freed platform (-1 if none).
     * @param nextPlatformNo Output: platform assigned to next train (-1 if none).
     * @param message Output status message.
     * @return true if departed successfully, false if train invalid or not currently assigned.
     */
    bool departTrain(int trainNo, int& freedPlatformNo, int& nextAllocatedTrainNo,
                     int& nextPlatformNo, std::string& message);

    /**
     * @brief Cancels a train. If waiting, removes from Min-Heap. If assigned, frees platform and auto-dispatches.
     * @param trainNo Train number to cancel.
     * @param message Output status message.
     * @return true if cancelled, false if invalid or already departed/cancelled.
     */
    bool cancelTrain(int trainNo, std::string& message);

    /**
     * @brief Searches for a train by number across the master registry.
     * @return Read-only pointer to train or nullptr if not found.
     * Time Complexity: O(n) where n = totalRegisteredTrains.
     */
    const Train* findTrain(int trainNo) const;

    /**
     * @brief Searches for a mutable train record by number.
     */
    Train* findTrainMutable(int trainNo);

    /**
     * @brief Displays complete list of all registered trains in the system.
     */
    void displayAllTrains() const;

    /**
     * @brief Displays only trains currently in the WAITING state.
     */
    void displayWaitingTrains() const;

    /**
     * @brief Displays only trains currently in the ASSIGNED state.
     */
    void displayAssignedTrains() const;

    /**
     * @brief Displays only trains that have completed their journey and DEPARTED.
     */
    void displayDepartedTrains() const;

    /**
     * @brief Displays complete comprehensive scheduling and station status report.
     */
    void displaySchedulingReport() const;

    /**
     * @brief Displays the Min-Heap array and tree visualization.
     */
    void displayHeap() const;

    /**
     * @brief Displays live platform occupancy status.
     */
    void displayPlatformStatus() const;

    /**
     * @brief Pre-populates the system with realistic sample Indian Railway trains for instant testing.
     */
    void seedSampleData();

    // Getters for status queries
    int getTotalRegistered() const { return totalRegisteredTrains; }
    int getWaitingCount() const { return waitingQueue.size(); }
    int getAvailablePlatformCount() const { return platformManager.getAvailableCount(); }
    int getOccupiedPlatformCount() const { return platformManager.getOccupiedCount(); }
    const MinHeap& getMinHeap() const { return waitingQueue; }
    const PlatformManager& getPlatformManager() const { return platformManager; }
};

#endif // TRAINMANAGER_H
