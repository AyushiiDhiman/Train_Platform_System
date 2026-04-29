#ifndef REALLOCATION_MODULE_H
#define REALLOCATION_MODULE_H

#include <string>
#include "delay_module.h"

// ============================================================
// Module 11: Reallocation Module
// Responsibility: Resolve platform conflicts after a delay
//
// Strategy:
//   1. Partial Reallocation (preferred):
//      Move only the conflicting train(s) to a free platform.
//   2. Full Reallocation (fallback):
//      Re-run the full greedy allocation on all trains.
// ============================================================

namespace ReallocationModule {

    // Resolve conflict from a delay result.
    // Updates allocation.txt and displays the updated schedule.
    void resolve(const DelayModule::DelayResult& delayResult,
                 const std::string& allocationFile = "allocation.txt");

} // namespace ReallocationModule

#endif // REALLOCATION_MODULE_H
