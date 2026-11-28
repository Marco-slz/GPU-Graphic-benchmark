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
  signals: 
    void gpuDeleted();
  public:
    StoredDeviceOverview(Backend &backend, int& currentGpuIndex, QWidget *parent = nullptr);
    void updateValues(int gpuPosition);
  private:
    void reset();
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
    QPushButton* deleteButton;
    int& m_currentGpuIndex;
};
