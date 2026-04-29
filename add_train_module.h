#ifndef ADD_TRAIN_MODULE_H
#define ADD_TRAIN_MODULE_H

#include <string>

// ============================================================
// Module 12: Add Train Module
// Responsibility: Add a new train to an existing live schedule
//   - Tries to fit new train onto an existing free platform
//   - If no platform free in that time window, creates a new one
//   - Updates both trains.txt and allocation.txt
//   - Does NOT re-run the full greedy algorithm
// ============================================================

namespace AddTrainModule {

    void addTrain(const std::string& trainsFile    = "trains.txt",
                  const std::string& allocFile     = "allocation.txt");

} // namespace AddTrainModule

#endif // ADD_TRAIN_MODULE_H
