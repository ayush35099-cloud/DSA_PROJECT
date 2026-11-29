#include "Utilities.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>

namespace Utils {

    bool isValidTimeFormat(const std::string& timeStr) {
        if (timeStr.length() != 5) return false;
        if (timeStr[2] != ':') return false;
        if (!isdigit(timeStr[0]) || !isdigit(timeStr[1])) return false;
        if (!isdigit(timeStr[3]) || !isdigit(timeStr[4])) return false;

        int hours = (timeStr[0] - '0') * 10 + (timeStr[1] - '0');
        int minutes = (timeStr[3] - '0') * 10 + (timeStr[4] - '0');

        return (hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59);
    }

    int timeToMinutes(const std::string& timeStr) {
        if (!isValidTimeFormat(timeStr)) return -1;
        int hours = (timeStr[0] - '0') * 10 + (timeStr[1] - '0');
        int minutes = (timeStr[3] - '0') * 10 + (timeStr[4] - '0');
        return hours * 60 + minutes;
    }

    std::string minutesToTime(int totalMinutes) {
        if (totalMinutes < 0) totalMinutes = 0;
        int normalized = totalMinutes % 1440; // wrap at 24 hours
        int hours = normalized / 60;
        int minutes = normalized % 60;

        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(2) << hours << ":"
            << std::setfill('0') << std::setw(2) << minutes;
        return oss.str();
    }

    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }

    bool isValidTrainNumber(int trainNo) {
        return (trainNo >= 1000 && trainNo <= 99999);
    }

    bool isValidPriority(int priority) {
        return (priority >= 1 && priority <= 5);
    }

    int getValidatedInt(const std::string& prompt, int minVal, int maxVal) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                if (value >= minVal && value <= maxVal) {
                    std::cin.ignore(10000, '\n');
                    return value;
                }
                std::cout << "  [ERROR] Value out of range. Please enter a number between "
                          << minVal << " and " << maxVal << ".\n";
            } else {
                std::cout << "  [ERROR] Invalid input. Please enter a valid integer.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
        }
    }

    std::string getValidatedTimeString(const std::string& prompt) {
        std::string timeStr;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, timeStr);
            timeStr = trim(timeStr);
            if (isValidTimeFormat(timeStr)) {
                return timeStr;
            }
            std::cout << "  [ERROR] Invalid time format. Please use 24-hour HH:MM format (00:00 - 23:59).\n";
        }
    }

    std::string getNonEmptyString(const std::string& prompt) {
        std::string input;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, input);
            input = trim(input);
            if (!input.empty()) {
                return input;
            }
            std::cout << "  [ERROR] Input cannot be empty. Please try again.\n";
        }
    }

    void printHeader(const std::string& title) {
        std::cout << "\n";
        printDivider('=', 80);
        std::cout << "   " << title << "\n";
        printDivider('=', 80);
    }

    void printDivider(char ch, int length) {
        for (int i = 0; i < length; ++i) {
            std::cout << ch;
        }
        std::cout << "\n";
    }

    void printSubDivider(char ch, int length) {
        for (int i = 0; i < length; ++i) {
            std::cout << ch;
        }
        std::cout << "\n";
    }

    void pausePrompt() {
        std::cout << "\nPress [ENTER] to return to menu...";
        std::string dummy;
        std::getline(std::cin, dummy);
    }

} // namespace Utils
