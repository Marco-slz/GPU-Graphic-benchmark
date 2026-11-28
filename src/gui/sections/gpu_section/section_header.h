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
 * Displays the available-GPU section title, selected model, and a vendor logo when a
 * supported vendor name matches.
 */
class Header : public QWidget
{
    Q_OBJECT
  public:
    /// Creates the heading using the parent page’s Backend and selection state.
    Header(Backend &backend, int& currentGpuIndex, QWidget *parent = nullptr);
    /// Refreshes the model label and vendor branding for the selected GPU position.
    void updateValues(int gpuPosition);

  private:
    /// Resource aliases supported by the vendor-logo lookup.
    std::vector<std::string> logos{"apple", "nvidia", "amd", "intel", "qualcomm", "samsung"};
    const QString m_title = "Available GPU Details";
    const QString m_sectionIcon = ":/icons/cpu";
    const QString m_description = "Properties and test parameters.";
    QLabel* m_gpuName;
    ImageLabel* m_vendorLogo;
    Backend &backend;
    int& m_currentGpuIndex;
    QVBoxLayout *rightLayout;
};
