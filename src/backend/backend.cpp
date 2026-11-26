#include "backend.h"

Backend::Backend(){

    availableGpus = GpuScanner();
    database = DatabaseManager();
    storedGpus = database.getGpus();

}

std::vector<Gpu> Backend::getAvailableGpus(){
    return availableGpus.getGpus();
}
std::vector<Gpu> Backend::getStoredGpus(){
    storedGpus = database.getGpus();
    return storedGpus;
}
void Backend::storeGpu(Gpu gpu){
    database.storeGpu(gpu);
}
void Backend::scanGpus(){
    availableGpus.scan();
}