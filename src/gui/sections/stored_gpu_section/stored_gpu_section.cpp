// Builds and styles the GPU section's header and overview panel.
#include "stored_gpu_section.h"
#include "message_dialog.h"

StoredGpuSection::StoredGpuSection(Backend &backend, QWidget *parent)
    : QWidget{parent}, backend(backend)
{

    // Create child panels and assign names used by the section stylesheet.
    header = new StoredHeader(backend, currentGpuIndex, this);
    header->setObjectName("header");
    header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    header->setFixedHeight(150);

    gpuOverview = new StoredDeviceOverview(backend, currentGpuIndex, this);
    gpuOverview->setObjectName("gpuOverview");
    gpuOverview->setFixedWidth(500);
    gpuOverview->setFixedHeight(774);
    
    testParameters = new TestResults(backend, this);
    testParameters->setObjectName("testParameters");
    gpuSelector = new StoredGpuSelector(backend, this);

    // Stack the header above the overview and define their visual boundaries.
    QHBoxLayout* contentLayout = new QHBoxLayout();
    contentLayout->addWidget(gpuOverview);
    contentLayout->addWidget(testParameters);
    mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(gpuSelector);
    mainLayout->addWidget(header);
    mainLayout->addLayout(contentLayout);
    this->setStyleSheet("StoredHeader#header{"
                        // "background-color: rgba(39, 118, 236, 0.56);"
                        "border-width: 1px;"
                        "border-style: solid;"
                        "border-color: rgb(10, 81, 186);}"
                        "StoredDeviceOverview#gpuOverview{"
                        // "background-color: rgba(39, 118, 236, 0.56);"
                        "border-width: 1px;"
                        "border-style: solid;"
                        "border-color: rgb(10, 81, 186);}"
                        "TestResults#testParameters{"
                        // "background-color: rgba(39, 118, 236, 0.56);"
                        "border-width: 1px;"
                        "border-style: solid;"
                        "border-color: rgb(10, 81, 186);}");
    

    connect(gpuSelector, &StoredGpuSelector::gpuRequested, this, [this](int index){
        currentGpuIndex = index;
    });
    connect(gpuSelector, &StoredGpuSelector::gpuRequested, gpuOverview, &StoredDeviceOverview::updateValues);
    connect(gpuSelector, &StoredGpuSelector::gpuRequested, header, &StoredHeader::updateValues);
    connect(gpuOverview, &StoredDeviceOverview::gpuDeleted, this, [this](){
        gpuSelector->updateValues(this->backend.getStoredGpus());
    });
}
