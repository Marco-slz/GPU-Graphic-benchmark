#pragma once
#include <QtWidgets>
#include<vector>
#include "gpu.h"
#include "backend.h"


/**
 * Scrollable selector for GPUs discovered by OpenCL. Button positions correspond to
 * positions in the collection supplied to updateValues.
 */
class GpuSelector : public QWidget{
    Q_OBJECT
    public:
        /// Creates the scan action and scrollable area.
        GpuSelector(Backend &backend, QWidget *parent = nullptr);
        /// Replaces the current buttons with one button per GPU in the supplied ordering.
        void updateValues( const std::vector <Gpu>& labels);
    signals:
        /// Emitted with the selected GPU position in the latest button list.
        void gpuRequested(int index);
    private:
        Backend &backend;
        /// Creates and inserts a fixed-minimum-size selection button into the scroll-area
        /// content.
        QPushButton* addButton(const QString label);
        /// Button order mirrors the GPU vector most recently passed to updateValues.
        std::vector <QPushButton*> availableGpus;
        QHBoxLayout *layout;
        /// Scrollable content widget that owns the generated selection buttons.
        QWidget* innerArea;
        QHBoxLayout *innerAreaLayout;
};
