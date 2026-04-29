#ifndef PLATFORM_MANAGER_H
#define PLATFORM_MANAGER_H

#include <vector>

// ============================================================
// Module 6: Dynamic Platform Management Module
// Responsibility: Manage platform IDs — creation and reuse
// ============================================================

namespace PlatformManager {

    class Manager {
    public:
        Manager();

        // Return a reusable platform ID if available, else create a new one
        int getAvailablePlatform();

        // Release a platform back to the pool for reuse
        void releasePlatform(int platformID);

        // Current number of platforms ever created
        int totalPlatformsCreated() const;

        // Reset the manager (used during reallocation)
        void reset();

    private:
        int nextID;                     // Next platform ID to assign
        std::vector<int> freePool;      // Pool of released platforms
    };

} // namespace PlatformManager

#endif // PLATFORM_MANAGER_H
