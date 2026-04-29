#ifndef DELAY_MODULE_H
#define DELAY_MODULE_H

#include <string>
#include <vector>
#include "train.h"

// ============================================================
// Module 10: Delay Handling Module
// Responsibility: Handle dynamic train delays and detect conflicts
// ============================================================

namespace DelayModule {

    struct DelayResult {
        bool conflictDetected;
        std::string affectedTrainID;
        std::string oldDeparture;
        std::string newDeparture;
        std::vector<std::string> conflictingTrains; // TrainIDs on same platform that overlap
    };

    // Apply delay to a train and detect platform conflicts.
    // Updates departure time in allocation.txt.
    // Returns result with conflict info for reallocation module.
    DelayResult applyDelay(const std::string& trainID,
                           int delayMinutes,
                           const std::string& allocationFile = "allocation.txt");

} // namespace DelayModule

#endif // DELAY_MODULE_H
