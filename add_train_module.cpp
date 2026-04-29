#include "add_train_module.h"
#include "file_handler.h"
#include "time_utils.h"
#include "output_module.h"
#include <iostream>
#include <fstream>
#include <set>
#include <algorithm>

// ============================================================
// Module 12: Add Train Module — Implementation
//
// Platform assignment logic:
//   For each existing platform (sorted lowest first):
//     Check if the new train's window overlaps with any train
//     already on that platform.
//     If no overlap → assign that platform (reuse).
//   If all existing platforms are busy → create a new one.
// ============================================================

namespace AddTrainModule {

    // Returns true if [arr1, dep1) overlaps with [arr2, dep2)
    static bool overlaps(int arr1, int dep1, int arr2, int dep2) {
        return arr1 < dep2 && dep1 > arr2;
    }

    void addTrain(const std::string& trainsFile, const std::string& allocFile) {

        // ── Step 1: Read current live schedule ──────────────────
        std::vector<Train> allTrains;
        int minPlatforms = 0;

        try {
            allTrains = FileHandler::readAllocation(allocFile);
        } catch (...) {
            std::cerr << "[Error] No existing schedule found. Run allocation first (Option 2).\n";
            return;
        }

        // Read MIN_PLATFORMS from file header
        {
            std::ifstream ifs(allocFile);
            std::string line; std::getline(ifs, line); // skip comment line
            std::string key;  ifs >> key >> minPlatforms;
        }

        // ── Step 2: Get new train details from user ──────────────
        std::string id, arr, dep;

        std::cout << "\n========================================\n";
        std::cout << "          ADD NEW TRAIN\n";
        std::cout << "========================================\n";

        // Check for duplicate ID
        while (true) {
            std::cout << "  Train ID       : ";
            std::cin >> id;
            bool duplicate = false;
            for (const auto& t : allTrains)
                if (t.trainID == id) { duplicate = true; break; }
            if (!duplicate) break;
            std::cerr << "  [Error] Train ID '" << id << "' already exists. Use a different ID.\n";
        }

        while (true) {
            std::cout << "  Arrival Time   (HH:MM): ";
            std::cin >> arr;
            if (TimeUtils::isValidTime(arr)) break;
            std::cerr << "  [Error] Invalid format. Use HH:MM (e.g., 09:30)\n";
        }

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

        Train newTrain(id, arr, dep);
        int newArr = TimeUtils::toMinutes(arr);
        int newDep = TimeUtils::toMinutes(dep);

        // ── Step 3: Find all existing platform IDs ───────────────
        std::set<int> allPlatformIDs;
        for (const auto& t : allTrains) allPlatformIDs.insert(t.platformID);

        // ── Step 4: Try to reuse an existing platform ────────────
        int assignedPlatform = -1;

        for (int pid : allPlatformIDs) {  // sorted ascending (std::set)
            bool platformFree = true;
            for (const auto& t : allTrains) {
                if (t.platformID != pid) continue;
                int tArr = TimeUtils::toMinutes(t.arrivalTime);
                int tDep = TimeUtils::toMinutes(t.departureTime);
                if (overlaps(newArr, newDep, tArr, tDep)) {
                    platformFree = false;
                    break;
                }
            }
            if (platformFree) {
                assignedPlatform = pid;
                break;
            }
        }

        // ── Step 5: Allocate new platform if needed ──────────────
        bool newPlatformCreated = false;
        if (assignedPlatform == -1) {
            assignedPlatform = allPlatformIDs.empty() ? 1 : *allPlatformIDs.rbegin() + 1;
            newPlatformCreated = true;
        }

        newTrain.platformID = assignedPlatform;

        // ── Step 6: Update minPlatforms ──────────────────────────
        // Recount max simultaneous occupancy with the new train included
        allTrains.push_back(newTrain);

        std::vector<std::pair<int,int>> events;
        for (const auto& t : allTrains) {
            events.push_back({TimeUtils::toMinutes(t.arrivalTime),  +1});
            events.push_back({TimeUtils::toMinutes(t.departureTime), -1});
        }
        std::sort(events.begin(), events.end());
        int cur = 0, maxP = 0;
        for (auto& ev : events) {
            int delta = ev.second;
            cur += delta;
            maxP = std::max(maxP, cur);
        }
        minPlatforms = maxP;

        // ── Step 7: Display result ───────────────────────────────
        std::cout << "\n";
        if (newPlatformCreated) {
            std::cout << "  No free platform available in that time window.\n";
            std::cout << "  New platform created: Platform " << assignedPlatform << "\n";
        } else {
            std::cout << "  Free platform found: Platform " << assignedPlatform << "\n";
        }
        std::cout << "  Train " << id << " assigned to Platform " << assignedPlatform << "\n";

        // ── Step 8: Save updated allocation ──────────────────────
        FileHandler::writeAllocation(allTrains, minPlatforms, allocFile);

        // Also append new train to trains.txt to keep it in sync
        std::vector<Train> originalTrains;
        try {
            originalTrains = FileHandler::readTrains(trainsFile);
        } catch (...) {}
        originalTrains.push_back(Train(id, arr, dep));
        FileHandler::writeTrains(originalTrains, trainsFile);

        std::cout << "\n";
        OutputModule::displayAllocation(allTrains, minPlatforms);
        std::cout << "Schedule updated successfully.\n";
    }

} // namespace AddTrainModule
