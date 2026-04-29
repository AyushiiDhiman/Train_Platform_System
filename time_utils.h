#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <string>

// ============================================================
// Module 3: Time Utility Module
// Responsibility: Handle time conversions and comparisons
// ============================================================

namespace TimeUtils {

    // Convert "HH:MM" string to total minutes from midnight
    int toMinutes(const std::string& timeStr);

    // Convert total minutes to "HH:MM" string
    std::string toHHMM(int minutes);

    // Add delay (in minutes) to a "HH:MM" time string
    std::string addDelay(const std::string& timeStr, int delayMinutes);

    // Compare two times: returns true if timeA < timeB
    bool isBefore(const std::string& timeA, const std::string& timeB);

    // Validate time format "HH:MM"
    bool isValidTime(const std::string& timeStr);

} // namespace TimeUtils

#endif // TIME_UTILS_H
