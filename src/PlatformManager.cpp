#include "PlatformManager.h"
#include "Utilities.h"
#include <iostream>
#include <iomanip>

PlatformManager::PlatformManager(int numPlatforms) {
    if (numPlatforms < 1) numPlatforms = 1;
    if (numPlatforms > MAX_PLATFORMS) numPlatforms = MAX_PLATFORMS;
    totalPlatforms = numPlatforms;

    for (int i = 0; i < totalPlatforms; ++i) {
        platforms[i].platformNumber = i + 1;
        platforms[i].isOccupied = false;
        platforms[i].occupiedTrainNumber = -1;
        platforms[i].trainName = "";
        platforms[i].assignedAtTime = "";
        platforms[i].expectedDepartureTime = "";
    }
}

int PlatformManager::findAvailablePlatform() const {
    for (int i = 0; i < totalPlatforms; ++i) {
        if (!platforms[i].isOccupied) {
            return platforms[i].platformNumber;
        }
    }
    return -1; // All platforms currently occupied
}

bool PlatformManager::allocatePlatform(int platformNumber, const Train& train, const std::string& currentTime) {
    if (platformNumber < 1 || platformNumber > totalPlatforms) return false;
    int idx = platformNumber - 1;

    if (platforms[idx].isOccupied) {
        return false; // Prevent double occupancy
    }

    platforms[idx].isOccupied = true;
    platforms[idx].occupiedTrainNumber = train.trainNumber;
    platforms[idx].trainName = train.trainName;
    platforms[idx].assignedAtTime = currentTime;
    platforms[idx].expectedDepartureTime = train.expectedDepartureTime;
    return true;
}

bool PlatformManager::releasePlatform(int platformNumber) {
    if (platformNumber < 1 || platformNumber > totalPlatforms) return false;
    int idx = platformNumber - 1;

    if (!platforms[idx].isOccupied) {
        return false; // Already vacant
    }

    platforms[idx].isOccupied = false;
    platforms[idx].occupiedTrainNumber = -1;
    platforms[idx].trainName = "";
    platforms[idx].assignedAtTime = "";
    platforms[idx].expectedDepartureTime = "";
    return true;
}

bool PlatformManager::releasePlatformByTrain(int trainNumber, int& outPlatformNumber) {
    for (int i = 0; i < totalPlatforms; ++i) {
        if (platforms[i].isOccupied && platforms[i].occupiedTrainNumber == trainNumber) {
            outPlatformNumber = platforms[i].platformNumber;
            return releasePlatform(outPlatformNumber);
        }
    }
    outPlatformNumber = -1;
    return false;
}

bool PlatformManager::updateDepartureTime(int platformNumber, const std::string& newDepartureTime) {
    if (platformNumber < 1 || platformNumber > totalPlatforms) return false;
    int idx = platformNumber - 1;
    if (!platforms[idx].isOccupied) return false;

    platforms[idx].expectedDepartureTime = newDepartureTime;
    return true;
}

void PlatformManager::displayPlatformStatus() const {
    std::cout << "\n=== STATION PLATFORM LIVE OCCUPANCY STATUS ===\n";
    std::cout << "Available: " << getAvailableCount() << " | Occupied: " << getOccupiedCount()
              << " | Total Platforms: " << totalPlatforms << "\n\n";

    std::cout << std::left
              << std::setw(12) << "Platform"
              << std::setw(14) << "Status"
              << std::setw(12) << "Train No"
              << std::setw(26) << "Train Name"
              << std::setw(16) << "Assigned At"
              << std::setw(16) << "Exp. Departure"
              << "\n";
    Utils::printDivider('-', 96);

    for (int i = 0; i < totalPlatforms; ++i) {
        const Platform& p = platforms[i];
        std::string status = p.isOccupied ? "OCCUPIED" : "AVAILABLE";
        std::string trainNoStr = p.isOccupied ? std::to_string(p.occupiedTrainNumber) : "---";
        std::string trainNameStr = p.isOccupied ? (p.trainName.length() > 24 ? p.trainName.substr(0, 22) + ".." : p.trainName) : "---";
        std::string assignedTime = p.isOccupied ? p.assignedAtTime : "---";
        std::string depTime = p.isOccupied ? p.expectedDepartureTime : "---";

        std::cout << std::left
                  << std::setw(12) << ("Platform " + std::to_string(p.platformNumber))
                  << std::setw(14) << status
                  << std::setw(12) << trainNoStr
                  << std::setw(26) << trainNameStr
                  << std::setw(16) << assignedTime
                  << std::setw(16) << depTime
                  << "\n";
    }
    Utils::printDivider('-', 96);
}

int PlatformManager::getAvailableCount() const {
    int count = 0;
    for (int i = 0; i < totalPlatforms; ++i) {
        if (!platforms[i].isOccupied) count++;
    }
    return count;
}

int PlatformManager::getOccupiedCount() const {
    int count = 0;
    for (int i = 0; i < totalPlatforms; ++i) {
        if (platforms[i].isOccupied) count++;
    }
    return count;
}

bool PlatformManager::isPlatformOccupied(int platformNumber) const {
    if (platformNumber < 1 || platformNumber > totalPlatforms) return false;
    return platforms[platformNumber - 1].isOccupied;
}

const Platform* PlatformManager::getPlatform(int platformNumber) const {
    if (platformNumber < 1 || platformNumber > totalPlatforms) return nullptr;
    return &platforms[platformNumber - 1];
}
