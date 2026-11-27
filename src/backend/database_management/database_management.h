#pragma once    
#include <QSqlDatabase>
#include <QSqlQuery>
#include <vector>
#include "gpu.h"
class DatabaseManager{
    public:
        DatabaseManager();
        void storeGpu(const Gpu &gpu);
       std::vector <Gpu> getGpus();
    private:
       bool initializeDatabase();
       QSqlDatabase db;
};
