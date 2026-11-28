#include "gpu_section.h"

// Compose the selector, heading, overview, and test panel; the current index is shared
// so selection and detail widgets stay synchronized.
GpuSection::GpuSection(Backend &backend, QWidget *parent)
    : QWidget{parent}, backend(backend)
{

    header = new Header(backend, currentGpuIndex, this);
    header->setObjectName("header");
    header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    header->setFixedHeight(150);

    gpuOverview = new DeviceOverview(backend, currentGpuIndex, this);
    gpuOverview->setObjectName("gpuOverview");
    gpuOverview->setFixedWidth(500);
    
    testParameters = new TestParameters(backend, this);
    testParameters->setObjectName("testParameters");
    gpuSelector = new GpuSelector(backend, this);

    // Place the hardware overview beside the test-parameter panel beneath the selector and
    // heading.
    QHBoxLayout* contentLayout = new QHBoxLayout();
    contentLayout->addWidget(gpuOverview);
    contentLayout->addWidget(testParameters);
    mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(gpuSelector);
    mainLayout->addWidget(header);
    mainLayout->addLayout(contentLayout);
    this->setStyleSheet("Header#header{"
                        // "background-color: rgba(39, 118, 236, 0.56);"
                        "border-width: 1px;"
                        "border-style: solid;"
                        "border-color: rgb(10, 81, 186);}"
                        "DeviceOverview#gpuOverview{"
                        // "background-color: rgba(39, 118, 236, 0.56);"
                        "border-width: 1px;"
                        "border-style: solid;"
                        "border-color: rgb(10, 81, 186);}"
                        "TestParameters#testParameters{"
                        // "background-color: rgba(39, 118, 236, 0.56);"
                        "border-width: 1px;"
                        "border-style: solid;"
                        "border-color: rgb(10, 81, 186);}");
    

    // Record the selected position before forwarding the same signal to dependent detail
    // widgets.
    connect(gpuSelector, &GpuSelector::gpuRequested, this, [this](int index){
        currentGpuIndex = index;
    });
    // Refresh the device properties and header from the selected available-list position.
    connect(gpuSelector, &GpuSelector::gpuRequested, gpuOverview, &DeviceOverview::updateValues);
    connect(gpuSelector, &GpuSelector::gpuRequested, header, &Header::updateValues);
}
