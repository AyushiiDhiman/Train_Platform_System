#include "reallocation_module.h"
#include "file_handler.h"
#include "allocation_module.h"
#include "output_module.h"
#include "time_utils.h"
#include <iostream>
#include <set>
#include <algorithm>
#include <fstream>

// ============================================================
// Module 11: Reallocation Module — Implementation
// ============================================================

namespace ReallocationModule {

    // ---- Helper: find a free platform at a given time window ----
    // Returns a platform ID not occupied in [arrivalMin, departureMin)
    // from the current allocation. Returns -1 if no free platform exists.
    static int findFreePlatform(const std::vector<Train>& trains,
                                 int arrMin, int depMin,
                                 const std::set<int>& usedPlatforms) {
        // Collect all existing platform IDs
        std::set<int> allPlatforms;
        for (const auto& t : trains) allPlatforms.insert(t.platformID);

        for (int pid : allPlatforms) {
            if (usedPlatforms.count(pid)) continue; // already blocked

            // Check if this platform is free during [arrMin, depMin)
            bool free = true;
            for (const auto& t : trains) {
                if (t.platformID != pid) continue;
                int tArr = TimeUtils::toMinutes(t.arrivalTime);
                int tDep = TimeUtils::toMinutes(t.departureTime);
                // Overlap check
                if (arrMin < tDep && depMin > tArr) {
                    free = false;
                    break;
                }
            }
            if (free) return pid;
        }
        return -1; // no existing platform free → need a new one
    }

    // ---- Partial Reallocation ----
    static bool partialReallocation(std::vector<Train>& trains,
                                     const std::vector<std::string>& conflictIDs,
                                     int& minPlatforms) {
        std::cout << "Attempting to resolve conflict...\n";

        // Collect all platform IDs currently in conflict zone
        std::set<int> blockedPlatforms;
        for (const auto& cid : conflictIDs) {
            for (const auto& t : trains)
                if (t.trainID == cid) blockedPlatforms.insert(t.platformID);
        }

        // Find all existing platform IDs to pick next available
        std::set<int> allPlatforms;
        for (const auto& t : trains) allPlatforms.insert(t.platformID);
        int nextNewPlatform = allPlatforms.empty() ? 1 : *allPlatforms.rbegin() + 1;

        for (const auto& cid : conflictIDs) {
            Train* conflict = nullptr;
            for (auto& t : trains) if (t.trainID == cid) { conflict = &t; break; }
            if (!conflict) continue;

            int arrMin = TimeUtils::toMinutes(conflict->arrivalTime);
            int depMin = TimeUtils::toMinutes(conflict->departureTime);

            int freePID = findFreePlatform(trains, arrMin, depMin, blockedPlatforms);
            if (freePID == -1) {
                // Assign a brand-new platform
                freePID = nextNewPlatform++;
            }

            std::cout << "  Train " << cid
                      << ": Platform " << conflict->platformID
                      << " -> Platform " << freePID << "\n";

            blockedPlatforms.insert(conflict->platformID);
            conflict->platformID = freePID;
            allPlatforms.insert(freePID);
        }

        // Recompute minPlatforms as max simultaneous occupancy
        // (count by sorting events)
        std::vector<std::pair<int,int>> events; // (time, +1 or -1)
        for (const auto& t : trains) {
            events.push_back({TimeUtils::toMinutes(t.arrivalTime),  +1});
            events.push_back({TimeUtils::toMinutes(t.departureTime), -1});
        }
        std::sort(events.begin(), events.end());
        int cur = 0, maxP = 0;
        for (auto& ev : events) {
            cur += ev.second;
            maxP = std::max(maxP, cur);
        }
        minPlatforms = maxP;
        return true;
    }

    // ---- Full Reallocation ----
    static void fullReallocation(std::vector<Train>& trains, int& minPlatforms) {
        std::cout << "Running full reallocation...\n";

        // Strip platform assignments and re-run greedy
        for (auto& t : trains) t.platformID = -1;
        auto result = AllocationModule::allocate(trains);
        trains = result.allocatedTrains;
        minPlatforms = result.minPlatformsRequired;
    }

    // ---- Main resolve function ----
    void resolve(const DelayModule::DelayResult& delayResult,
                 const std::string& allocationFile) {
        if (!delayResult.conflictDetected) {
            std::cout << "No conflict to resolve.\n";
            return;
        }

        // Read current allocation (already updated with new departure)
        std::vector<Train> trains;
        int minPlatforms = 0;

        try {
            trains = FileHandler::readAllocation(allocationFile);
        } catch (const std::exception& e) {
            std::cerr << "[Error] " << e.what() << "\n";
            return;
        }

        // Read MIN_PLATFORMS from file header
        {
            std::ifstream ifs(allocationFile);
            std::string line; std::getline(ifs, line); // skip comment
            std::string key; ifs >> key >> minPlatforms;
        }

        // Apply the updated departure to our in-memory list
        for (auto& t : trains) {
            if (t.trainID == delayResult.affectedTrainID)
                t.departureTime = delayResult.newDeparture;
        }

        bool success = partialReallocation(trains, delayResult.conflictingTrains, minPlatforms);
        if (!success) {
            fullReallocation(trains, minPlatforms);
        }

        // Save and display the updated allocation
        OutputModule::saveAndDisplay(trains, minPlatforms, allocationFile);
        std::cout << "Conflict resolved. Schedule updated.\n";
    }

} // namespace ReallocationModule
