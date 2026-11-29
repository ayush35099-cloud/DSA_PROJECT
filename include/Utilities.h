#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>

namespace Utils {

    /**
     * @brief Validates if string follows strict 24-hour HH:MM format.
     * @param timeStr Input string.
     * @return true if valid, false otherwise.
     */
    bool isValidTimeFormat(const std::string& timeStr);

    /**
     * @brief Converts "HH:MM" string to cumulative minutes from 00:00.
     * @param timeStr Time formatted as HH:MM.
     * @return Total minutes (0 to 1439).
     */
    int timeToMinutes(const std::string& timeStr);

    /**
     * @brief Converts cumulative minutes to formatted "HH:MM" string.
     * @param totalMinutes Total minutes (wraps or caps to 24h as needed).
     * @return Formatted string "HH:MM".
     */
    std::string minutesToTime(int totalMinutes);

    /**
     * @brief Trims leading and trailing whitespace from string.
     */
    std::string trim(const std::string& str);

    /**
     * @brief Validates whether a train number is within valid range (1000 - 99999).
     */
    bool isValidTrainNumber(int trainNo);

    /**
     * @brief Validates if priority level is between 1 and 5 inclusive.
     */
    bool isValidPriority(int priority);

    /**
     * @brief Prompts user and reads a validated integer within [minVal, maxVal].
     */
    int getValidatedInt(const std::string& prompt, int minVal, int maxVal);

    /**
     * @brief Prompts user and reads a validated HH:MM time string.
     */
    std::string getValidatedTimeString(const std::string& prompt);

    /**
     * @brief Prompts user and reads a non-empty string.
     */
    std::string getNonEmptyString(const std::string& prompt);

    /**
     * @brief Prints a standardized decorative banner header.
     */
    void printHeader(const std::string& title);

    /**
     * @brief Prints a divider line with specified character and length.
     */
    void printDivider(char ch = '=', int length = 80);

    /**
     * @brief Prints a secondary dashed divider line.
     */
    void printSubDivider(char ch = '-', int length = 80);

    /**
     * @brief Prompts user to press Enter to continue.
     */
    void pausePrompt();

} // namespace Utils

#endif // UTILITIES_H
