#ifndef SORTING_MODULE_H
#define SORTING_MODULE_H

#include <vector>
#include "train.h"

// ============================================================
// Module 4: Sorting Module
// Responsibility: Prepare train data for greedy processing
// ============================================================

namespace SortingModule {

    // Sort trains by arrival time (ascending); stable sort for equal times
    void sortByArrival(std::vector<Train>& trains);

} // namespace SortingModule

#endif // SORTING_MODULE_H
