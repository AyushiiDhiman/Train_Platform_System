#include "priority_queue_module.h"
#include <stdexcept>

// ============================================================
// Module 5: Priority Queue Module — Implementation
// ============================================================

namespace PQModule {

    void MinHeap::insert(int departureMinutes, int platformID) {
        heap.push({departureMinutes, platformID});
    }

    PlatformEntry MinHeap::extractMin() {
        if (heap.empty())
            throw std::runtime_error("[PQModule] Heap is empty — cannot extract.");
        PlatformEntry top = heap.top();
        heap.pop();
        return top;
    }

    PlatformEntry MinHeap::peekMin() const {
        if (heap.empty())
            throw std::runtime_error("[PQModule] Heap is empty — cannot peek.");
        return heap.top();
    }

    bool MinHeap::empty() const {
        return heap.empty();
    }

    int MinHeap::size() const {
        return static_cast<int>(heap.size());
    }

} // namespace PQModule
