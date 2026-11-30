#pragma once

#include "image_label.h"
#include "backend.h"
#include "gpu.h"
#include <QPixmap>
#include <QtWidgets>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
/**
 * Displays the saved-GPU section title, selected model, and matching supported-vendor logo.
 */
class StoredHeader : public QWidget
{
    Q_OBJECT
  public:
    /// Creates the stored-device heading using the parent’s Backend and selection state.
    StoredHeader(Backend &backend, int& currentGpuIndex, QWidget *parent = nullptr);
    /// Refreshes the model label and vendor logo from the selected stored record.
    void updateValues(int gpuPosition);

  private:
    /// Resource aliases supported by the stored vendor-logo lookup.
    std::vector<std::string> logos{"apple", "nvidia", "amd", "intel", "qualcomm", "samsung"};
    const QString m_title = "Stored GPU Details";
    const QString m_sectionIcon = ":/icons/cpu";
    const QString m_description = "Properties, performance, and test results.";
    QLabel* m_gpuName;
    ImageLabel* m_vendorLogo;
    Backend &backend;
    int& m_currentGpuIndex;
    QVBoxLayout *rightLayout;
};
