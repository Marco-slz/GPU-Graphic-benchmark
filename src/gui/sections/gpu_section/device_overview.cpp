// Builds the GPU overview panel from a title, image, and labeled fields.
#include "device_overview.h"
#include "message_dialog.h"
#include <stdexcept>

DeviceOverview::DeviceOverview(Backend &backend, int &currentGpuIndex,
                               QWidget *parent)
    : QWidget(parent), backend(backend), m_currentGpuIndex{currentGpuIndex}
{
    // Enable stylesheet backgrounds for this custom widget.
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    // Prepare the panel title and illustrative GPU image.
    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);
    saveButton = new QPushButton("Save");
    saveButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    saveButton->setStyleSheet("background-color: #6dbdd5");
    saveButton->setEnabled(false);
    titleLabel->setObjectName("titleLabel");
    auto *gpuImage = new ImageLabel();
    gpuImage->setImagePixmap(QPixmap(m_gpuImage));
    gpuImage->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(saveButton);

    model = new QLabel("-");
    vendor = new QLabel("-");
    vram = new QLabel("-");
    baseClock = new QLabel("-");
    unifiedMemory = new QLabel("-");
    // Lay out placeholder values beside the core GPU specification labels.
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setAlignment(Qt::AlignTop);
    formLayout->addRow(tr("&Vendor:"), vendor);
    formLayout->addRow(tr("&Model:"), model);
    formLayout->addRow(tr("&VRAM:"), vram);
    formLayout->addRow(tr("&Base Clock:"), baseClock);
    formLayout->addRow(tr("&Unified Memory:"), unifiedMemory);

    mainLayout->addLayout(headerLayout, 1);
    mainLayout->addWidget(gpuImage, 20, Qt::AlignTop);
    mainLayout->addLayout(formLayout, 100);
    mainLayout->setAlignment(formLayout, Qt::AlignTop);
    this->setStyleSheet("#titleLabel { font-size: 20px}");

    connect(saveButton, &QPushButton::clicked, this,
            [this]()
            {
                try
                {
                    this->backend.storeGpu(
                        this->backend.getAvailableGpus()[m_currentGpuIndex]);

                    MessageDialog::showInfo(this, "Message",
                                            "The GPU was succesfully saved.");
                }

                catch (const std::runtime_error &e)
                {
                    MessageDialog::showInfo(this, "Message",
                                            "Could not save the GPU.");
                }
            });
}

void DeviceOverview::updateValues(int gpuPosition)
{
    saveButton->setEnabled(true);
    auto *currentGpu = new Gpu(backend.getAvailableGpus()[gpuPosition]);
    vendor->setText(QString::fromStdString(currentGpu->get_vendor()));
    model->setText(QString::fromStdString(currentGpu->get_model()));
    vram->setText(QString::number(currentGpu->get_vramCapacity() /
                                  (1024.0 * 1024 * 1024)) +
                  " GiB");
    baseClock->setText(QString::number(currentGpu->get_clockSpeed() / 1000.0) +
                       " GHz");
    unifiedMemory->setText(currentGpu->get_unifiedMemory() ? "TRUE" : "FALSE");
}
