#pragma once    
#include <QSqlDatabase>
#include <QSqlQuery>
#include <vector>
#include "gpu.h"
class DatabaseManager{
    public:
        DatabaseManager();
        void storeGpu(const Gpu &gpu);
        void deleteGpu(const Gpu& gpu);
        void getStoredGpus(std::vector <Gpu>& storedGpus);
    private:
       bool initializeDatabase();
       QSqlDatabase db;
};
