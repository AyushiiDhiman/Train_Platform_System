#include <iostream>
#include <fstream>
#include <string>
#include <limits>

#include "input_module.h"
#include "file_handler.h"
#include "sorting_module.h"
#include "allocation_module.h"
#include "output_module.h"
#include "query_module.h"
#include "delay_module.h"
#include "reallocation_module.h"
#include "add_train_module.h"
#include "time_utils.h"

void printMenu() {
    std::cout << "\n╔════════════════════════════════════════╗\n";
    std::cout << "║   TRAIN PLATFORM SCHEDULING SYSTEM     ║\n";
    std::cout << "╠════════════════════════════════════════╣\n";
    std::cout << "║  1. Enter train data                   ║\n";
    std::cout << "║  2. Run allocation                     ║\n";
    std::cout << "║  3. Query platform status at a time    ║\n";
    std::cout << "║  4. Apply delay to a train             ║\n";
    std::cout << "║  5. View current schedule              ║\n";
    std::cout << "║  6. Add a new train to schedule        ║\n";
    std::cout << "║  0. Exit                               ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";
    std::cout << "Choice: ";
}

int main() {
    int choice = -1;

    while (true) {
        printMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "[Error] Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        else if (choice == 1) {
            InputModule::collectAndSave("trains.txt");
            std::cout << "Run Option 2 to generate the platform schedule.\n";
        }

        else if (choice == 2) {
            try {
                std::vector<Train> trains = FileHandler::readTrains("trains.txt");
                if (trains.empty()) {
                    std::cout << "No trains found. Please enter train data first (Option 1).\n";
                    continue;
                }
                SortingModule::sortByArrival(trains);
                auto result = AllocationModule::allocate(trains);
                OutputModule::saveAndDisplay(result.allocatedTrains,
                                             result.minPlatformsRequired,
                                             "allocation.txt");
            } catch (const std::exception& e) {
                std::cerr << "[Error] " << e.what() << "\n";
            }
        }

        else if (choice == 3) {
            std::string t;
            std::cout << "Enter query time (HH:MM): ";
            std::cin >> t;
            QueryModule::queryAtTime(t, "allocation.txt");
        }

        else if (choice == 4) {
            std::string tid;
            int delay;
            std::cout << "Enter Train ID: ";
            std::cin >> tid;
            std::cout << "Enter delay in minutes: ";
            std::cin >> delay;

            if (delay <= 0) {
                std::cout << "[Error] Delay must be a positive number of minutes.\n";
                continue;
            }

            DelayModule::DelayResult dr =
                DelayModule::applyDelay(tid, delay, "allocation.txt");

            if (dr.conflictDetected) {
                ReallocationModule::resolve(dr, "allocation.txt");
            }
        }

        else if (choice == 5) {
            try {
                std::vector<Train> trains = FileHandler::readAllocation("allocation.txt");
                std::ifstream ifs("allocation.txt");
                std::string line; std::getline(ifs, line);
                std::string key; int minP; ifs >> key >> minP;
                ifs.close();
                OutputModule::displayAllocation(trains, minP);
            } catch (const std::exception& e) {
                std::cerr << "[Error] " << e.what()
                          << "\n  Run Option 2 first to generate a schedule.\n";
            }
        }

        else if (choice == 6) {
            AddTrainModule::addTrain("trains.txt", "allocation.txt");
        }

        else {
            std::cout << "[Error] Invalid option. Choose 0-6.\n";
        }
    }

    return 0;
}
