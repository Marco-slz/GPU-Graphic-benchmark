// Declares the GPU section that combines its heading and device overview.
#pragma once
#include "stored_device_overview.h"
#include "stored_gpu_selector.h"
#include "stored_section_header.h"
#include "backend.h"
#include "test_results.h"
#include <QPixmap>
#include <QtWidgets>
// Main content widget for the selected GPU section.
class StoredGpuSection : public QWidget
{
  public:
    StoredGpuSection(Backend &backend, QWidget *parent = nullptr);

  private:
    Backend &backend;
    StoredHeader *header;
    StoredDeviceOverview *gpuOverview;
    QLabel *centralImage;
    QVBoxLayout *mainLayout;
    StoredGpuSelector *gpuSelector;
    TestResults *testParameters; 
    int currentGpuIndex = -1;
};
