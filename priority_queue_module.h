#ifndef PRIORITY_QUEUE_MODULE_H
#define PRIORITY_QUEUE_MODULE_H

#include <queue>
#include <utility>

// ============================================================
// Module 5: Priority Queue Module (Min-Heap)
// Responsibility: Track earliest-departing platform efficiently
// Pair: (departure_time_in_minutes, platform_id)
// ============================================================

namespace PQModule {

    using PlatformEntry = std::pair<int, int>; // (departure_minutes, platform_id)

    class MinHeap {
    public:
        // Insert (departure_time_minutes, platform_id)
        void insert(int departureMinutes, int platformID);

        // Extract the entry with smallest departure time
        PlatformEntry extractMin();

        // Peek at the entry with smallest departure time
        PlatformEntry peekMin() const;

        // Check if heap is empty
        bool empty() const;

        // Return current size
        int size() const;

    private:
        // min-heap: smallest departure time at top
        std::priority_queue<
            PlatformEntry,
            std::vector<PlatformEntry>,
            std::greater<PlatformEntry>
        > heap;
    };

} // namespace PQModule

#endif // PRIORITY_QUEUE_MODULE_H
