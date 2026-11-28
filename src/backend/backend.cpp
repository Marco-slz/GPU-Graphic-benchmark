#include "backend.h"

Backend::Backend(){

    scan(availableGpus);
    database.getStoredGpus(storedGpus);

}

const std::vector<Gpu>& Backend::getAvailableGpus(){
    return availableGpus;
}
const std::vector<Gpu>& Backend::getStoredGpus(){
    storedGpus.clear();
    database.getStoredGpus(storedGpus);
    return storedGpus;
}

void Backend::storeGpu(const Gpu& gpu){
    database.storeGpu(gpu);
}
void Backend::scanGpus(){
    scan(availableGpus);
}

void Backend::deleteGpu(const Gpu& gpu ){
    database.deleteGpu(gpu);
}