#include "time_utils.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

// ============================================================
// Module 3: Time Utility Module — Implementation
// ============================================================

namespace TimeUtils {

    int toMinutes(const std::string& timeStr) {
        if (!isValidTime(timeStr))
            throw std::invalid_argument("Invalid time format: " + timeStr);
        int hh = std::stoi(timeStr.substr(0, 2));
        int mm = std::stoi(timeStr.substr(3, 2));
        return hh * 60 + mm;
    }

    std::string toHHMM(int minutes) {
        if (minutes < 0) minutes = 0;
        int hh = (minutes / 60) % 24;
        int mm = minutes % 60;
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << hh
            << ":" << std::setw(2) << std::setfill('0') << mm;
        return oss.str();
    }

    std::string addDelay(const std::string& timeStr, int delayMinutes) {
        int total = toMinutes(timeStr) + delayMinutes;
        return toHHMM(total);
    }

    bool isBefore(const std::string& timeA, const std::string& timeB) {
        return toMinutes(timeA) < toMinutes(timeB);
    }

    bool isValidTime(const std::string& timeStr) {
        if (timeStr.size() != 5) return false;
        if (timeStr[2] != ':') return false;
        for (int i = 0; i < 5; i++) {
            if (i == 2) continue;
            if (!isdigit(timeStr[i])) return false;
        }
        int hh = std::stoi(timeStr.substr(0, 2));
        int mm = std::stoi(timeStr.substr(3, 2));
        return (hh >= 0 && hh < 24 && mm >= 0 && mm < 60);
    }

} // namespace TimeUtils
