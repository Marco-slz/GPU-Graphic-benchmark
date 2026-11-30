#include "gpu_selector.h"
#include "message_dialog.h"
#include "qt_conversions.h"
#include "stdexcept"
GpuSelector::GpuSelector(Backend &backend, QWidget *parent)
    : QWidget(parent), backend(backend)
{
    innerArea = new QWidget(this);
    innerAreaLayout = new QHBoxLayout(innerArea);
    auto *scanButton = addButton("Scan");

    auto *scrollArea = new QScrollArea();
    // scrollArea->setBackgroundRole(QPalette::Dark);
    scrollArea->setStyleSheet("background: transparent; border: none;");
    scrollArea->viewport()->setStyleSheet("background: transparent;");

    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(innerArea);

    layout = new QHBoxLayout(this);
    layout->addWidget(scanButton);
    layout->addWidget(scrollArea, 10);

    connect(scanButton, &QPushButton::clicked, this,
            [this]()
            {
                try
                {
                    this->backend.scanGpus();
                    updateValues(this->backend.getAvailableGpus());
                    if (this->backend.getAvailableGpus().empty())
                    {
                        MessageDialog::showInfo(this, "Message",
                                                "There are not available GPUs");
                    }
                }
                catch (const std::exception& e)
                {
                    MessageDialog::showInfo(this, "Message",
                                                QString("Could not retrieve GPUs. %1").arg(e.what()) );
                }
            });
}

void GpuSelector::updateValues(const std::vector<Gpu> &labels)
{
    // Remove old buttons from the layout and defer destruction through Qt’s
    // event loop before rebuilding the list.
    for (size_t i = 0; i < availableGpus.size(); i++)
    {
        innerAreaLayout->removeWidget(availableGpus[i]);
        availableGpus[i]->deleteLater();
    }
    availableGpus.clear();
    for (size_t i = 0; i < labels.size(); i++)
    {
        auto *button = addButton(toQString(labels[i].get_model()));
        availableGpus.push_back(button);
        connect(button, &QPushButton::clicked, this,
                // Capture the current list position by value so the click
                // reports the button’s own index.
                [this, i]() { emit gpuRequested(static_cast<int>(i)); });
    }
}

QPushButton *GpuSelector::addButton(const QString label)
{

    auto *button = new QPushButton(label, this);
    button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    button->setStyleSheet("background-color: #6dbdd5");
    button->setMinimumSize(120, 40);
    innerAreaLayout->addWidget(button);
    return button;
}
