#pragma once
#include "device_overview.h"
#include "gpu_selector.h"
#include "section_header.h"
#include "backend.h"
#include "test_parameters.h"
#include <QPixmap>
#include <QtWidgets>
#include "gpu.h"
#include "sphere_test_result.h"
/**
 * Available-GPU page that coordinates selection, device details, branding, and the test-
 * parameter panel. Its children share the parent-owned current selection index.
 */
class GpuSection : public QWidget
{
    Q_OBJECT
  public:
    /// Builds the available-GPU page and wires selector events to its detail widgets.
    GpuSection(Backend &backend, QWidget *parent = nullptr);

  signals:
    void sphereTestRecorded(const SphereTestSummary &summary);

  private:
    Backend &backend;
    Header *header;
    DeviceOverview *gpuOverview;
    QLabel *centralImage;
    QVBoxLayout *mainLayout;
    GpuSelector *gpuSelector;
    TestParameters *testParameters; 
    /// No GPU is selected until the selector emits an index.
    Gpu currentGpu;
};
