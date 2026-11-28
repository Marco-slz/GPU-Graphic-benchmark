// Declares the panel that presents a GPU image and basic device fields.
#pragma once

#include "backend.h"
#include "image_label.h"
#include <QPixmap>
#include <QtWidgets>

// Overview widget for a GPU's identifying and specification information.
class StoredDeviceOverview : public QWidget
{
    Q_OBJECT
  public:
    StoredDeviceOverview(Backend &backend, int& currentGpuIndex, QWidget *parent = nullptr);
    void updateValues(int gpuPosition);
  private:
    Backend &backend;
    const QString m_title = "GPU Overview";
    const QString m_gpuImage = ":/images/gpuImage";
    QLabel* model;
    QLabel* vendor;
    QLabel* vram;
    QLabel* baseClock;
    QLabel* unifiedMemory;
    QLabel* gpuName;
    QTextEdit* gpuDescription;
    int& m_currentGpuIndex;
};
