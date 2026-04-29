#ifndef ALLOCATION_MODULE_H
#define ALLOCATION_MODULE_H

#include <vector>
#include <string>
#include "train.h"

// ============================================================
// Module 7: Allocation Module
// Responsibility: Core greedy scheduling logic
// ============================================================

namespace AllocationModule {

    struct AllocationResult {
        std::vector<Train> allocatedTrains;
        int minPlatformsRequired;
    };

    // Run the greedy platform allocation algorithm on a sorted list of trains
    AllocationResult allocate(std::vector<Train> trains);

} // namespace AllocationModule

#endif // ALLOCATION_MODULE_H
