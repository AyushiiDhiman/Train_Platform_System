#include "sorting_module.h"
#include "time_utils.h"
#include <algorithm>

// ============================================================
// Module 4: Sorting Module — Implementation
// ============================================================

namespace SortingModule {

    void sortByArrival(std::vector<Train>& trains) {
        // Stable sort preserves original order for trains with equal arrival times
        std::stable_sort(trains.begin(), trains.end(),
            [](const Train& a, const Train& b) {
                return TimeUtils::toMinutes(a.arrivalTime) < TimeUtils::toMinutes(b.arrivalTime);
            });
    }

} // namespace SortingModule
