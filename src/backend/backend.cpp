#include "backend.h"

Backend::Backend(){

    scan(availableGpus);
    storedGpus = database.getGpus();

}

const std::vector<Gpu>& Backend::getAvailableGpus(){
    return availableGpus;
}
std::vector<Gpu> Backend::getStoredGpus(){
    storedGpus = database.getGpus();
    return storedGpus;
}
void Backend::storeGpu(Gpu gpu){
    database.storeGpu(gpu);
}
void Backend::scanGpus(){
    scan(availableGpus);
}