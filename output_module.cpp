#include "output_module.h"
#include "file_handler.h"
#include <iostream>
#include <iomanip>

// ============================================================
// Module 8: Output Module — Implementation
// ============================================================

namespace OutputModule {

    void displayAllocation(const std::vector<Train>& trains, int minPlatforms) {
        std::cout << "\n========================================\n";
        std::cout << "       PLATFORM ALLOCATION RESULTS      \n";
        std::cout << "========================================\n";
        std::cout << std::left
                  << std::setw(12) << "Train ID"
                  << std::setw(12) << "Arrival"
                  << std::setw(14) << "Departure"
                  << std::setw(10) << "Platform"
                  << "\n";
        std::cout << "----------------------------------------\n";

        for (const auto& t : trains) {
            std::cout << std::left
                      << std::setw(12) << t.trainID
                      << std::setw(12) << t.arrivalTime
                      << std::setw(14) << t.departureTime
                      << std::setw(10) << t.platformID
                      << "\n";
        }

        std::cout << "========================================\n";
        std::cout << "  Minimum Platforms Required: " << minPlatforms << "\n";
        std::cout << "========================================\n";
    }

    void saveAndDisplay(const std::vector<Train>& trains,
                        int minPlatforms,
                        const std::string& filename) {
        displayAllocation(trains, minPlatforms);
        FileHandler::writeAllocation(trains, minPlatforms, filename);
        std::cout << "Schedule saved successfully.\n";
    }

} // namespace OutputModule
