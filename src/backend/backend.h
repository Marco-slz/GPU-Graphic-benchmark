#pragma once

#include "database_management.h"
#include "gpu.h"
#include "gpu_scanner.h"
#include <vector>
#include "test.h"
/**
 * Application-facing facade for GPU discovery and persistence. It owns the database service
 * and cached device collections. The vector objects remain owned by Backend; iterators and
 * references to elements may be invalidated when a collection is refreshed.
 */
class Backend{
    public:
        /// Performs the initial hardware scan and loads the saved GPU collection.
        Backend();
        /// Returns the GPUs from the most recent scan without copying the collection.
        const std::vector<Gpu>& getAvailableGpus();
        /// Refreshes the cached available-GPU collection from OpenCL.
        void scanGpus();
        /// Reloads saved GPUs from SQLite and returns the refreshed internal collection.
        const std::vector<Gpu>& getStoredGpus(); 
        /// Persists a GPU and its properties as one database operation.
        void storeGpu(const Gpu& gpu);
        /// Deletes a saved GPU using its persisted identifier.
        void deleteGpu(const Gpu& gpu);
        void createTest(const Gpu& currentGpu);
    private:
        std::vector <Test> tests;
        /// Owned persistence service; its connection is created with this Backend.
        DatabaseManager database;
        /// Latest OpenCL scan result; scanGpus replaces its contents.
        std::vector <Gpu> availableGpus;
        /// Cached SQLite result; getStoredGpus clears and repopulates it.
        std::vector <Gpu> storedGpus;
};