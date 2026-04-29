#include "query_module.h"
#include "file_handler.h"
#include "time_utils.h"
#include <iostream>
#include <iomanip>
#include <set>
#include <map>

// ============================================================
// Module 9: Query Module — Implementation
// ============================================================

namespace QueryModule {

    void queryAtTime(const std::string& queryTime, const std::string& allocationFile) {
        if (!TimeUtils::isValidTime(queryTime)) {
            std::cerr << "[QueryModule] Invalid time format: " << queryTime << "\n";
            return;
        }

        std::vector<Train> trains;
        try {
            trains = FileHandler::readAllocation(allocationFile);
        } catch (const std::exception& e) {
            std::cerr << "[QueryModule] " << e.what() << "\n";
            return;
        }

        int queryMin = TimeUtils::toMinutes(queryTime);

        // Collect all known platform IDs
        std::set<int> allPlatforms;
        for (const auto& t : trains) allPlatforms.insert(t.platformID);

        // Find occupied platforms at the given time
        std::map<int, Train> occupied;
        for (const auto& t : trains) {
            int arrMin = TimeUtils::toMinutes(t.arrivalTime);
            int depMin = TimeUtils::toMinutes(t.departureTime);
            if (arrMin <= queryMin && queryMin < depMin) {
                occupied[t.platformID] = t;
            }
        }

        // Determine free platforms
        std::vector<int> freePlatforms;
        for (int pid : allPlatforms) {
            if (occupied.find(pid) == occupied.end())
                freePlatforms.push_back(pid);
        }

        // Display results
        std::cout << "\n========================================\n";
        std::cout << "  STATUS AT TIME: " << queryTime << "\n";
        std::cout << "========================================\n";

        std::cout << "\n[OCCUPIED PLATFORMS]\n";
        if (occupied.empty()) {
            std::cout << "  (none)\n";
        } else {
            std::cout << std::left
                      << std::setw(10) << "Platform"
                      << std::setw(12) << "Train ID"
                      << std::setw(12) << "Arrival"
                      << std::setw(12) << "Departure"
                      << "\n";
            std::cout << "----------------------------------------\n";
            for (const auto& entry : occupied) {
                int pid = entry.first;
                const Train& t = entry.second;
                std::cout << std::left
                          << std::setw(10) << pid
                          << std::setw(12) << t.trainID
                          << std::setw(12) << t.arrivalTime
                          << std::setw(12) << t.departureTime
                          << "\n";
            }
        }

        std::cout << "\n[FREE PLATFORMS]\n";
        if (freePlatforms.empty()) {
            std::cout << "  (none)\n";
        } else {
            std::cout << "  Platforms: ";
            for (int pid : freePlatforms) std::cout << pid << " ";
            std::cout << "\n";
        }

        std::cout << "\nTotal platforms: " << allPlatforms.size()
                  << "  |  Occupied: " << occupied.size()
                  << "  |  Free: " << freePlatforms.size() << "\n";
        std::cout << "========================================\n";
    }

} // namespace QueryModule
