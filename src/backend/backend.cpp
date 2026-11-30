#include "backend.h"

// Initializes the service once, then populates both in-memory views before the GUI
// requests data.
Backend::Backend(){

    //scan(availableGpus);
    database.getStoredGpus(storedGpus);
    latestSphereResult = database.getLatestSphereResult();

}

const std::vector<Gpu>& Backend::getAvailableGpus(){
    return availableGpus;
}
// Refresh the cache in place so callers receive a current database snapshot rather than
// stale records.
const std::vector<Gpu>& Backend::getStoredGpus(){
    storedGpus.clear();
    database.getStoredGpus(storedGpus);
    return storedGpus;
}

void Backend::storeGpu(const Gpu& gpu){
    database.storeGpu(gpu);
}
// scan clears the target vector before repopulating it, keeping this cache aligned with
// the latest hardware query.
void Backend::scanGpus(){
    scan(availableGpus);
}

void Backend::deleteGpu(const Gpu& gpu ){
    database.deleteGpu(gpu);
}

void Backend::createTest(const Gpu& currentGpu){
    tests.push_back(Test{currentGpu});
    tests.back().run_test(Test::BenchmarkName::benchmark);
}

void Backend::storeSphereResult(const SphereTestSummary& summary){
    if (!summary.valid)
        return;
    latestSphereResult = summary;
    database.storeSphereResult(summary);
}

SphereTestSummary Backend::getLatestSphereResult(const std::string& gpuModel) const{
    if (!gpuModel.empty()) {
        SphereTestSummary specific = database.getLatestSphereResult(gpuModel);
        if (specific.valid)
            return specific;
    }
    return latestSphereResult;
}