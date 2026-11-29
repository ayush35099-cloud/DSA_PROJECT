#ifndef TRAIN_H
#define TRAIN_H

#include <string>

/**
 * @brief Represents the lifecycle states of a train in the railway system.
 */
enum class TrainState {
    WAITING,    ///< Train registered, currently queued in the Min-Heap waiting for an available platform
    ASSIGNED,   ///< Train currently occupying or assigned to a specific railway platform
    DEPARTED,   ///< Train has departed from the platform; platform released; record retained in history
    CANCELLED   ///< Train cancelled before or after platform allocation
};

/**
 * @brief Represents an incoming or registered train with complete scheduling details.
 */
struct Train {
    int trainNumber;                    ///< Unique 4-5 digit train identifier
    std::string trainName;              ///< Name of the train (e.g., "Rajdhani Express")
    std::string source;                 ///< Originating station
    std::string destination;            ///< Final destination station
    std::string scheduledArrivalTime;   ///< Scheduled arrival time in HH:MM (24-hour format)
    std::string expectedDepartureTime;  ///< Expected departure time in HH:MM (24-hour format)
    int arrivalMinutes;                 ///< Arrival time converted to minutes from 00:00 (for numerical comparisons)
    int departureMinutes;               ///< Departure time converted to minutes from 00:00
    int priorityLevel;                  ///< Priority level: 1 (Highest: Emergency/VIP) to 5 (Lowest: Freight)
    TrainState state;                   ///< Current lifecycle state
    int assignedPlatform;               ///< Allocated platform number (1-indexed; -1 if unassigned)
    std::string actualArrivalTime;      ///< Recorded time when platform was assigned
    int delayMinutes;                   ///< Cumulative delay in minutes
    int heapIndex;                      ///< Current index within the Min-Heap array (-1 if not in heap)
    int scheduleVersion;                ///< Monotonic version to safeguard against stale heap operations

    /**
     * @brief Default constructor initializing train to empty / unassigned state.
     */
    Train()
        : trainNumber(0),
          trainName(""),
          source(""),
          destination(""),
          scheduledArrivalTime("00:00"),
          expectedDepartureTime("00:00"),
          arrivalMinutes(0),
          departureMinutes(0),
          priorityLevel(3),
          state(TrainState::WAITING),
          assignedPlatform(-1),
          actualArrivalTime(""),
          delayMinutes(0),
          heapIndex(-1),
          scheduleVersion(1) {}

    /**
     * @brief Parameterized constructor for registering a new train.
     */
    Train(int number, const std::string& name, const std::string& src, const std::string& dest,
          const std::string& arrTime, const std::string& depTime, int arrMin, int depMin,
          int priority)
        : trainNumber(number),
          trainName(name),
          source(src),
          destination(dest),
          scheduledArrivalTime(arrTime),
          expectedDepartureTime(depTime),
          arrivalMinutes(arrMin),
          departureMinutes(depMin),
          priorityLevel(priority),
          state(TrainState::WAITING),
          assignedPlatform(-1),
          actualArrivalTime(""),
          delayMinutes(0),
          heapIndex(-1),
          scheduleVersion(1) {}

    /**
     * @brief Get human-readable description of current state.
     */
    std::string getStateString() const {
        switch (state) {
            case TrainState::WAITING:   return "WAITING";
            case TrainState::ASSIGNED:  return "ASSIGNED";
            case TrainState::DEPARTED:  return "DEPARTED";
            case TrainState::CANCELLED: return "CANCELLED";
            default:                    return "UNKNOWN";
        }
    }

    /**
     * @brief Get human-readable priority category.
     */
    std::string getPriorityString() const {
        switch (priorityLevel) {
            case 1:  return "1 - Emergency / VIP";
            case 2:  return "2 - Superfast / Rajdhani";
            case 3:  return "3 - Express / Mail";
            case 4:  return "4 - Passenger / Local";
            case 5:  return "5 - Freight / Goods";
            default: return std::to_string(priorityLevel) + " - Custom";
        }
    }
};

#endif // TRAIN_H
