#ifndef TRAIN_H
#define TRAIN_H

#include <string>

// ============================================================
// Shared Data Structure: Train
// Used across all modules for consistent data representation
// ============================================================

struct Train {
    std::string trainID;
    std::string arrivalTime;    // "HH:MM"
    std::string departureTime;  // "HH:MM"
    int platformID = -1;        // assigned platform (-1 = unassigned)

    Train() = default;
    Train(const std::string& id, const std::string& arr, const std::string& dep)
        : trainID(id), arrivalTime(arr), departureTime(dep), platformID(-1) {}
};

#endif // TRAIN_H
