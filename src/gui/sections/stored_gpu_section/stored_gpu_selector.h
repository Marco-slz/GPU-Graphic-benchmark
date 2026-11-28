#pragma once
#include <QtWidgets>
#include<vector>
#include "gpu.h"
#include "backend.h"


class StoredGpuSelector : public QWidget{
    Q_OBJECT
    public:
        StoredGpuSelector(Backend &backend, QWidget *parent = nullptr);
        void updateValues( const std::vector <Gpu>& labels);
    signals:
        void gpuRequested(int index);
    private:
        Backend &backend;
        QPushButton* addButton(const QString label);
        std::vector <QPushButton*> availableGpus;
        QHBoxLayout *layout;
        QWidget* innerArea;
        QHBoxLayout *innerAreaLayout;
};
