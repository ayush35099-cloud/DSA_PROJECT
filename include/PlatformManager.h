#ifndef PLATFORMMANAGER_H
#define PLATFORMMANAGER_H

#include "Train.h"
#include <string>

/**
 * @brief Represents a physical railway platform at the station.
 */
struct Platform {
    int platformNumber;                 ///< 1-based platform identifier
    bool isOccupied;                    ///< Occupancy flag
    int occupiedTrainNumber;            ///< Train number currently occupying (-1 if vacant)
    std::string trainName;              ///< Name of currently berthed train
    std::string assignedAtTime;         ///< Timestamp when allocation occurred
    std::string expectedDepartureTime;  ///< Expected departure timestamp

    Platform()
        : platformNumber(0),
          isOccupied(false),
          occupiedTrainNumber(-1),
          trainName(""),
          assignedAtTime(""),
          expectedDepartureTime("") {}
};

/**
 * @brief Manages platform allocations, status tracking, and dispatching.
 *
 * Implemented using a fixed-size array without STL containers.
 * Prevents double allocations and guarantees platform exclusivity.
 */
class PlatformManager {
public:
    static const int MAX_PLATFORMS = 10;

private:
    Platform platforms[MAX_PLATFORMS];  ///< Fixed array of physical station platforms
    int totalPlatforms;                 ///< Active number of platforms configured (default 5)

public:
    /**
     * @brief Initializes platform manager with specified platform count.
     * @param numPlatforms Number of platforms (clamped between 1 and MAX_PLATFORMS).
     */
    explicit PlatformManager(int numPlatforms = 5);

    /**
     * @brief Finds the lowest numbered available platform.
     * @return Platform number (1-based) if available, or -1 if all platforms occupied.
     * Time Complexity: O(p) where p = totalPlatforms.
     */
    int findAvailablePlatform() const;

    /**
     * @brief Allocates an available platform to a designated train.
     * @param platformNumber 1-based platform index.
     * @param train The train being berthed.
     * @param currentTime Timestamp of allocation.
     * @return true if successfully allocated, false if platform occupied or invalid.
     * Time Complexity: O(1).
     */
    bool allocatePlatform(int platformNumber, const Train& train, const std::string& currentTime);

    /**
     * @brief Releases an occupied platform.
     * @param platformNumber 1-based platform index.
     * @return true if successfully released, false if already vacant or invalid.
     * Time Complexity: O(1).
     */
    bool releasePlatform(int platformNumber);

    /**
     * @brief Locates and releases the platform occupied by a specific train number.
     * @param trainNumber Target train number.
     * @param outPlatformNumber Output parameter holding the released platform number.
     * @return true if train was found on a platform and freed, false otherwise.
     * Time Complexity: O(p).
     */
    bool releasePlatformByTrain(int trainNumber, int& outPlatformNumber);

    /**
     * @brief Updates departure time for an occupied platform (e.g. after delay).
     * @param platformNumber 1-based platform index.
     * @param newDepartureTime Updated HH:MM departure time.
     * @return true if updated, false if platform vacant or invalid.
     */
    bool updateDepartureTime(int platformNumber, const std::string& newDepartureTime);

    /**
     * @brief Displays real-time status of all platforms in formatted table.
     */
    void displayPlatformStatus() const;

    /**
     * @brief Counts number of vacant platforms.
     */
    int getAvailableCount() const;

    /**
     * @brief Counts number of occupied platforms.
     */
    int getOccupiedCount() const;

    /**
     * @brief Returns total configured platform count.
     */
    int getTotalPlatforms() const { return totalPlatforms; }

    /**
     * @brief Checks if specific platform is occupied.
     */
    bool isPlatformOccupied(int platformNumber) const;

    /**
     * @brief Retrieves read-only pointer to a platform.
     */
    const Platform* getPlatform(int platformNumber) const;
};

#endif // PLATFORMMANAGER_H
