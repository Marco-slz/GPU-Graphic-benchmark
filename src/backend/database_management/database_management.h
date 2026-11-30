#pragma once    
#include <QSqlDatabase>
#include <QSqlQuery>
#include <vector>
#include "gpu.h"
#include "sphere_test_result.h"
/**
 * Owns the Qt SQLite connection and encapsulates schema setup and GPU persistence. Database
 * failures are propagated as std::runtime_error so the caller can present them.
 */
class DatabaseManager{
    public:
        /// Opens the SQLite file and initializes the schema when the database file is first
        /// created.
        DatabaseManager();
        /// Stores device metadata and GPU properties atomically; failures roll back the
        /// transaction.
        void storeGpu(const Gpu &gpu);
        /// Deletes GPU properties and the owning device record atomically, using the GPU
        /// database ID.
        void deleteGpu(const Gpu& gpu);
        /// Appends rows from the device/GPU join to the caller-provided vector; callers should
        /// clear it before requesting a full refresh.
        void getStoredGpus(std::vector <Gpu>& storedGpus);
        /// Persists a completed sphere stress-test summary into SQLite.
        void storeSphereResult(const SphereTestSummary &summary);
        /// Returns the most recently persisted sphere result, optionally filtered by GPU model.
        SphereTestSummary getLatestSphereResult(const std::string &gpuModel = "") const;
    private:
       /// Executes the SQL statements embedded in the Qt resource and reports whether every
       /// statement succeeded.
       bool initializeDatabase();
       /// Qt SQL connection used by every query owned by this manager.
       QSqlDatabase db;
};
