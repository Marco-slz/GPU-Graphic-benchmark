#pragma once
#include <QtWidgets>
#include<vector>
#include "gpu.h"
#include "backend.h"


/**
 * Scrollable selector for persisted GPU records. Emitted indexes refer to the current
 * ordered result returned by Backend.
 */
class StoredGpuSelector : public QWidget{
    Q_OBJECT
    public:
        /// Creates the search action and scrollable button area.
        StoredGpuSelector(Backend &backend, QWidget *parent = nullptr);
        /// Rebuilds the selector buttons to match the supplied stored-record ordering.
        void updateValues( const std::vector <Gpu>& labels);
    signals:
        /// Emitted with the position of the selected record in the current selector list.
        void gpuRequested(int index);
    private:
        Backend &backend;
        /// Creates a styled button in the scroll-area content.
        QPushButton* addButton(const QString label);
        /// Button order mirrors the stored-GPU vector most recently passed to updateValues.
        std::vector <QPushButton*> availableGpus;
        QHBoxLayout *layout;
        /// Scrollable content widget that owns the generated selection buttons.
        QWidget* innerArea;
        QHBoxLayout *innerAreaLayout;
};
