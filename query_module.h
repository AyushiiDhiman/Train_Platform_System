#ifndef QUERY_MODULE_H
#define QUERY_MODULE_H

#include <string>

// ============================================================
// Module 9: Query Module (Time-Based Status)
// Responsibility: Show platform status at a given query time
// A train occupies a platform when: arrival <= t < departure
// ============================================================

namespace QueryModule {

    // Query platform status at time t (format "HH:MM")
    // Reads from allocation.txt and displays:
    //   - Occupied platforms (with train details)
    //   - Free platforms
    void queryAtTime(const std::string& queryTime,
                     const std::string& allocationFile = "allocation.txt");

} // namespace QueryModule

#endif // QUERY_MODULE_H
