#include "platform_manager.h"
#include <algorithm>

// ============================================================
// Module 6: Dynamic Platform Management Module — Implementation
// ============================================================

namespace PlatformManager {

    Manager::Manager() : nextID(1) {}

    int Manager::getAvailablePlatform() {
        if (!freePool.empty()) {
            // Reuse the smallest available platform ID (for cleaner output)
            std::sort(freePool.begin(), freePool.end());
            int id = freePool.front();
            freePool.erase(freePool.begin());
            return id;
        }
        // Allocate a new platform
        return nextID++;
    }

    void Manager::releasePlatform(int platformID) {
        freePool.push_back(platformID);
    }

    int Manager::totalPlatformsCreated() const {
        return nextID - 1;
    }

    void Manager::reset() {
        nextID = 1;
        freePool.clear();
    }

} // namespace PlatformManager
