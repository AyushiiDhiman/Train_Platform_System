#ifndef OUTPUT_MODULE_H
#define OUTPUT_MODULE_H

#include <vector>
#include <string>
#include "train.h"

// ============================================================
// Module 8: Output Module
// Responsibility: Display results and write to allocation.txt
// ============================================================

namespace OutputModule {

    // Display allocation results to console
    void displayAllocation(const std::vector<Train>& trains, int minPlatforms);

    // Write allocation results to file and display them
    void saveAndDisplay(const std::vector<Train>& trains,
                        int minPlatforms,
                        const std::string& filename = "allocation.txt");

} // namespace OutputModule

#endif // OUTPUT_MODULE_H
