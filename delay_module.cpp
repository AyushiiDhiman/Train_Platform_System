#include "delay_module.h"
#include "file_handler.h"
#include "time_utils.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// ============================================================
// Module 10: Delay Handling Module — Implementation
//
// Conflict Rule:
//   After extending a train's departure, check all other trains
//   on the same platform. If any other train's arrival < new departure
//   of the delayed train, a conflict exists.
// ============================================================

namespace DelayModule {

    DelayResult applyDelay(const std::string& trainID,
                           int delayMinutes,
                           const std::string& allocationFile) {
        DelayResult result;
        result.conflictDetected = false;
        result.affectedTrainID = trainID;

        // Read current allocations
        std::vector<Train> trains;
        try {
            trains = FileHandler::readAllocation(allocationFile);
        } catch (const std::exception& e) {
            std::cerr << "[Error] " << e.what() << "\n";
            return result;
        }

        // Find the delayed train
        Train* delayed = nullptr;
        for (auto& t : trains) {
            if (t.trainID == trainID) {
                delayed = &t;
                break;
            }
        }

        if (!delayed) {
            std::cerr << "[Error] Train '" << trainID << "' not found.\n";
            return result;
        }

        result.oldDeparture = delayed->departureTime;
        result.newDeparture = TimeUtils::addDelay(delayed->departureTime, delayMinutes);
        delayed->departureTime = result.newDeparture;

        int newDepMin = TimeUtils::toMinutes(result.newDeparture);
        int delayedPlatform = delayed->platformID;

        std::cout << "Train " << trainID
                  << " departure updated: "
                  << result.oldDeparture << " -> " << result.newDeparture
                  << " (+" << delayMinutes << " min) on Platform " << delayedPlatform << "\n";

        // Detect conflicts: other trains on the same platform
        // whose arrival is before the new departure of the delayed train
        for (const auto& t : trains) {
            if (t.trainID == trainID) continue;
            if (t.platformID != delayedPlatform) continue;

            int otherArrMin = TimeUtils::toMinutes(t.arrivalTime);
            int otherDepMin = TimeUtils::toMinutes(t.departureTime);

            // Overlap: delayed train's new departure > other train's arrival
            // and delayed train's arrival < other train's departure
            int delayedArrMin = TimeUtils::toMinutes(delayed->arrivalTime);
            if (delayedArrMin < otherDepMin && newDepMin > otherArrMin) {
                result.conflictDetected = true;
                result.conflictingTrains.push_back(t.trainID);
            }
        }

        if (result.conflictDetected) {
            std::cout << "WARNING: Conflict detected on Platform "
                      << delayedPlatform << " with train(s): ";
            for (const auto& cid : result.conflictingTrains)
                std::cout << cid << " ";
            std::cout << "\nReallocation will be triggered automatically.\n";
        } else {
            std::cout << "No conflict detected. Schedule updated.\n";
            // Read MIN_PLATFORMS for re-writing
            std::ifstream ifs(allocationFile);
            std::string line; std::getline(ifs, line);
            std::string key; int minP; ifs >> key >> minP; ifs.close();
            FileHandler::writeAllocation(trains, minP, allocationFile);
        }

        return result;
    }

} // namespace DelayModule
