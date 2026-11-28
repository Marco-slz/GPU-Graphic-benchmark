// Declares the heading widget for GPU details, including vendor branding.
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
// Presents the section title, description, GPU name, and vendor logo.
class StoredHeader : public QWidget
{
    Q_OBJECT
  public:
    StoredHeader(Backend &backend, int& currentGpuIndex, QWidget *parent = nullptr);
    void updateValues(int gpuPosition);

  private:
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
