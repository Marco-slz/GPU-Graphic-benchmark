#pragma once

#include "backend.h"
#include "image_label.h"
#include "gpu.h"
#include <QPixmap>
#include <QtWidgets>

/**
 * Displays discovered hardware properties and collects the user name and optional
 * description before saving. The Backend and selected-index reference are borrowed from the
 * parent page.
 */
class DeviceOverview : public QWidget
{
    Q_OBJECT
  public:
    /// Builds the overview and save form for the available-GPU page.
    DeviceOverview(Backend &backend, Gpu& currentGpu, QWidget *parent = nullptr);
    /// Displays the GPU at the supplied available-list position and enables metadata entry.
    void updateValues(Gpu currentGpu);
  private:
    Backend &backend;
    const QString m_title = "GPU Overview";
    const QString m_gpuImage = ":/images/gpuImage";
    QLabel* model;
    QLabel* vendor;
    QLabel* vram;
    QLabel* baseClock;
    QLabel* unifiedMemory;
    /// Borrowed selection state shared with GpuSection and read by the save callback.
    Gpu& m_currentGpu;
    QPushButton* saveButton;
    QLineEdit* gpuName;
    QTextEdit* gpuDescription;
};
