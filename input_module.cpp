#include "input_module.h"
#include "time_utils.h"
#include "file_handler.h"
#include <iostream>
#include <stdexcept>

// ============================================================
// Module 1: Input Module — Implementation
// ============================================================

namespace InputModule {

    void collectAndSave(const std::string& filename) {
        int n;
        std::cout << "========================================\n";
        std::cout << "       TRAIN PLATFORM SYSTEM - INPUT    \n";
        std::cout << "========================================\n";
        std::cout << "Enter number of trains: ";
        std::cin >> n;

        if (n <= 0) {
            std::cerr << "[Error] Number of trains must be positive.\n";
            return;
        }

        std::vector<Train> trains;
        trains.reserve(n);

        for (int i = 0; i < n; i++) {
            std::string id, arr, dep;
            std::cout << "\n--- Train " << (i + 1) << " ---\n";

            std::cout << "  Train ID       : ";
            std::cin >> id;

            // Validate arrival time
            while (true) {
                std::cout << "  Arrival Time   (HH:MM): ";
                std::cin >> arr;
                if (TimeUtils::isValidTime(arr)) break;
                std::cerr << "  [Error] Invalid format. Use HH:MM (e.g., 09:30)\n";
            }

            // Validate departure time
            while (true) {
                std::cout << "  Departure Time (HH:MM): ";
                std::cin >> dep;
                if (!TimeUtils::isValidTime(dep)) {
                    std::cerr << "  [Error] Invalid format. Use HH:MM (e.g., 10:45)\n";
                    continue;
                }
                if (TimeUtils::toMinutes(dep) <= TimeUtils::toMinutes(arr)) {
                    std::cerr << "  [Error] Departure must be after arrival.\n";
                    continue;
                }
                break;
            }

            trains.emplace_back(id, arr, dep);
        }

        FileHandler::writeTrains(trains, filename);
        std::cout << "\n" << n << " train(s) saved successfully.\n";
    }

    std::vector<Train> loadFromFile(const std::string& filename) {
        return FileHandler::readTrains(filename);
    }

} // namespace InputModule
