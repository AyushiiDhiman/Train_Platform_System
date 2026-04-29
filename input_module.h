#ifndef INPUT_MODULE_H
#define INPUT_MODULE_H

#include <vector>
#include <string>
#include "train.h"

// ============================================================
// Module 1: Input Module
// Responsibility: Collect train data and store into trains.txt
// ============================================================

namespace InputModule {

    // Prompt user to enter n trains interactively and save to trains.txt
    void collectAndSave(const std::string& filename = "trains.txt");

    // Load trains from a pre-existing trains.txt (for programmatic use)
    std::vector<Train> loadFromFile(const std::string& filename = "trains.txt");

} // namespace InputModule

#endif // INPUT_MODULE_H
