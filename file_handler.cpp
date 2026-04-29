#include "file_handler.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

// ============================================================
// Module 2: File Handling Module — Implementation
// File format for trains.txt:
//   TrainID ArrivalTime DepartureTime
// File format for allocation.txt:
//   TrainID ArrivalTime DepartureTime PlatformID
// ============================================================

namespace FileHandler {

    void writeTrains(const std::vector<Train>& trains, const std::string& filename) {
        std::ofstream ofs(filename);
        if (!ofs.is_open())
            throw std::runtime_error("[FileHandler] Cannot open file for writing: " + filename);

        ofs << trains.size() << "\n";
        for (const auto& t : trains) {
            ofs << t.trainID << " "
                << t.arrivalTime << " "
                << t.departureTime << "\n";
        }
        ofs.close();
    }

    std::vector<Train> readTrains(const std::string& filename) {
        std::ifstream ifs(filename);
        if (!ifs.is_open())
            throw std::runtime_error("[FileHandler] Cannot open file for reading: " + filename);

        std::vector<Train> trains;
        int n;
        ifs >> n;

        for (int i = 0; i < n; i++) {
            std::string id, arr, dep;
            ifs >> id >> arr >> dep;
            trains.emplace_back(id, arr, dep);
        }
        ifs.close();
        return trains;
    }

    void writeAllocation(const std::vector<Train>& trains,
                         int minPlatforms,
                         const std::string& filename) {
        std::ofstream ofs(filename);
        if (!ofs.is_open())
            throw std::runtime_error("[FileHandler] Cannot open file for writing: " + filename);

        ofs << "# TrainID  Arrival  Departure  Platform\n";
        ofs << "MIN_PLATFORMS " << minPlatforms << "\n";
        ofs << trains.size() << "\n";
        for (const auto& t : trains) {
            ofs << t.trainID << " "
                << t.arrivalTime << " "
                << t.departureTime << " "
                << t.platformID << "\n";
        }
        ofs.close();
    }

    std::vector<Train> readAllocation(const std::string& filename) {
        std::ifstream ifs(filename);
        if (!ifs.is_open())
            throw std::runtime_error("[FileHandler] Cannot open file for reading: " + filename);

        std::vector<Train> trains;
        std::string line;

        // Skip comment line
        std::getline(ifs, line);

        // Read MIN_PLATFORMS line
        std::getline(ifs, line);

        // Read count
        int n;
        ifs >> n;

        for (int i = 0; i < n; i++) {
            std::string id, arr, dep;
            int plat;
            ifs >> id >> arr >> dep >> plat;
            Train t(id, arr, dep);
            t.platformID = plat;
            trains.push_back(t);
        }
        ifs.close();
        return trains;
    }

    bool updateDeparture(const std::string& trainID,
                         const std::string& newDeparture,
                         const std::string& filename) {
        std::vector<Train> trains = readAllocation(filename);
        bool found = false;
        int minPlat = 0;

        // Re-read MIN_PLATFORMS value
        std::ifstream ifs(filename);
        std::string line;
        std::getline(ifs, line); // skip comment
        std::string key; ifs >> key >> minPlat;
        ifs.close();

        for (auto& t : trains) {
            if (t.trainID == trainID) {
                t.departureTime = newDeparture;
                found = true;
            }
        }

        if (found) {
            writeAllocation(trains, minPlat, filename);
        }
        return found;
    }

} // namespace FileHandler
