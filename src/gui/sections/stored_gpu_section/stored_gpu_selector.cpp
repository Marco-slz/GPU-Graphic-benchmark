#include "stored_gpu_selector.h"
#include "message_dialog.h"
#include "qt_conversions.h"
StoredGpuSelector::StoredGpuSelector(Backend &backend, QWidget *parent)
    : QWidget(parent), backend(backend)
{
    innerArea = new QWidget(this);
    innerAreaLayout = new QHBoxLayout(innerArea);
    auto *searchButton = addButton("Search");

    auto *scrollArea = new QScrollArea();
    // scrollArea->setBackgroundRole(QPalette::Dark);
    scrollArea->setStyleSheet("background: transparent; border: none;");
    scrollArea->viewport()->setStyleSheet("background: transparent;");

    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(innerArea);

    layout = new QHBoxLayout(this);
    layout->addWidget(searchButton);
    layout->addWidget(scrollArea, 10);

    connect(searchButton, &QPushButton::clicked, this,
            [this]()
            {
                updateValues(this->backend.getStoredGpus());
                // An empty persisted collection is a valid state; inform the user rather than showing a
                // blank selector.
                if (this->backend.getStoredGpus().empty())
                {
                    MessageDialog::showInfo(this, "Message",
                                            "There are not stored GPUs");
                }
            });
}

void StoredGpuSelector::updateValues(const std::vector<Gpu> &labels)
{
    // Detach old buttons and defer their destruction to Qt before rebuilding the stored-
    // record list.
    for (size_t i = 0; i < availableGpus.size(); i++)
    {
        innerAreaLayout->removeWidget(availableGpus[i]);
        availableGpus[i]->deleteLater();
    }
    availableGpus.clear();
    for (size_t i = 0; i < labels.size(); i++)
    {
        auto *button = addButton(toQString(labels[i].get_name()));
        availableGpus.push_back(button);
        connect(button, &QPushButton::clicked, this,
                // Capture each button’s position by value to report the correct record when clicked.
                [this, i]() { emit gpuRequested(static_cast<int>(i)); });
    }
}

QPushButton *StoredGpuSelector::addButton(const QString label)
{

    auto *button = new QPushButton(label, this);
    button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    button->setStyleSheet("background-color: #6dbdd5");
    button->setMinimumSize(120, 40);
    innerAreaLayout->addWidget(button);
    return button;
}
