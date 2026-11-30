#pragma once
#include "stored_device_overview.h"
#include "stored_gpu_selector.h"
#include "stored_section_header.h"
#include "backend.h"
#include "test_results.h"
#include "sphere_test_result.h"
#include <QPixmap>
#include <QtWidgets>
/**
 * Saved-GPU page that coordinates record selection, detail display, deletion refresh, and
 * the test-results panel.
 */
class StoredGpuSection : public QWidget
{
    Q_OBJECT
  public:
    /// Builds the saved-GPU page and connects selection and deletion notifications.
    StoredGpuSection(Backend &backend, QWidget *parent = nullptr);
    void updateSphereResults(const SphereTestSummary &summary);

  private:
    Backend &backend;
    StoredHeader *header;
    StoredDeviceOverview *gpuOverview;
    QLabel *centralImage;
    QVBoxLayout *mainLayout;
    StoredGpuSelector *gpuSelector;
    TestResults *testParameters; 
    /// No saved GPU is selected until the selector emits an index.
    int currentGpuIndex = -1;
};
