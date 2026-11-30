#pragma once

#include "backend.h"
#include "image_label.h"
#include <QPixmap>
#include <QtWidgets>

/**
 * Read-only detail view for a saved GPU with a delete action. The Backend and current-index
 * reference are borrowed from the parent page.
 */
class StoredDeviceOverview : public QWidget
{
    Q_OBJECT
  signals: 
    /// Emitted only after the selected GPU has been deleted successfully and the view has
    /// been reset.
    void gpuDeleted();
  public:
    /// Constructs the saved-device detail panel and its delete action.
    StoredDeviceOverview(Backend &backend, int& currentGpuIndex, QWidget *parent = nullptr);
    /// Displays the persisted GPU at the supplied result position and enables deletion.
    void updateValues(int gpuPosition);
  private:
    /// Clears the displayed record and disables the delete action until another GPU is
    /// selected.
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
    /// Borrowed selection state shared with StoredGpuSection and read by the delete
    /// callback.
    int& m_currentGpuIndex;
};
