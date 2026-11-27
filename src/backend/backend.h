#pragma once

#include "database_management.h"
#include "gpu.h"
#include "gpu_scanner.h"
#include <vector>

class Backend{
    public:
        Backend();
        const std::vector<Gpu>& getAvailableGpus();
        void scanGpus();
        std::vector<Gpu> getStoredGpus(); 
        void storeGpu(Gpu gpu);
    private:
        DatabaseManager database;
        std::vector <Gpu> availableGpus;
        std::vector <Gpu> storedGpus;
};