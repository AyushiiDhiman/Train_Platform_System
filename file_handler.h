#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <vector>
#include <string>
#include "train.h"

// ============================================================
// Module 2: File Handling Module
// Responsibility: All file read/write operations
// ============================================================

namespace FileHandler {

    // Write list of trains (without platform) to trains.txt
    void writeTrains(const std::vector<Train>& trains, const std::string& filename = "trains.txt");

    // Read trains from trains.txt
    std::vector<Train> readTrains(const std::string& filename = "trains.txt");

    // Write allocation results to allocation.txt
    void writeAllocation(const std::vector<Train>& trains,
                         int minPlatforms,
                         const std::string& filename = "allocation.txt");

    // Read allocation from allocation.txt
    std::vector<Train> readAllocation(const std::string& filename = "allocation.txt");

    // Update departure time for a specific TrainID in allocation.txt
    bool updateDeparture(const std::string& trainID,
                         const std::string& newDeparture,
                         const std::string& filename = "allocation.txt");

} // namespace FileHandler

#endif // FILE_HANDLER_H
