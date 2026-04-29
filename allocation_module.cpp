#include "allocation_module.h"
#include "sorting_module.h"
#include "priority_queue_module.h"
#include "platform_manager.h"
#include "time_utils.h"
#include <algorithm>
#include <iostream>

// ============================================================
// Module 7: Allocation Module — Implementation
//
// Greedy Algorithm:
//   For each train (sorted by arrival):
//     If any platform is free (earliest departure <= arrival),
//       reuse that platform.
//     Else:
//       Allocate a new platform.
//   Track maximum simultaneous platforms = minimum platforms needed.
// ============================================================

namespace AllocationModule {

    AllocationResult allocate(std::vector<Train> trains) {
        // Step 1: Sort trains by arrival time
        SortingModule::sortByArrival(trains);

        // Step 2: Initialize helper modules
        PQModule::MinHeap heap;       // (departure_minutes, platform_id)
        PlatformManager::Manager mgr;
        int maxPlatforms = 0;

        // Step 3: Greedy assignment
        for (auto& train : trains) {
            int arrivalMin = TimeUtils::toMinutes(train.arrivalTime);

            if (!heap.empty() && heap.peekMin().first <= arrivalMin) {
                // Reuse platform: earliest departure is at or before this arrival
                auto extracted = heap.extractMin();
                int platID = extracted.second;
                mgr.releasePlatform(platID);
            }

            // Assign a platform (new or reused)
            int assignedPlat = mgr.getAvailablePlatform();
            train.platformID = assignedPlat;

            int depMin = TimeUtils::toMinutes(train.departureTime);
            heap.insert(depMin, assignedPlat);

            // Track maximum concurrent platforms
            int active = heap.size();
            if (active > maxPlatforms) maxPlatforms = active;
        }

        return {trains, maxPlatforms};
    }

} // namespace AllocationModule
