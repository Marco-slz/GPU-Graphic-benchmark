// Builds the GPU overview panel from a title, image, and labeled fields.
#include "stored_device_overview.h"
#include "message_dialog.h"

StoredDeviceOverview::StoredDeviceOverview(Backend &backend,
                                           int &currentGpuIndex,
                                           QWidget *parent)
    : QWidget(parent), backend(backend), m_currentGpuIndex{currentGpuIndex}
{
    // Enable stylesheet backgrounds for this custom widget.
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    // Prepare the panel title and illustrative GPU image.
    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);

    titleLabel->setObjectName("titleLabel");
    auto *gpuImage = new ImageLabel();
    gpuImage->setImagePixmap(QPixmap(m_gpuImage));
    gpuImage->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    headerLayout->addWidget(titleLabel);

    model = new QLabel("-");
    vendor = new QLabel("-");
    vram = new QLabel("-");
    baseClock = new QLabel("-");
    unifiedMemory = new QLabel("-");
    gpuName = new QLabel("-");
    gpuDescription = new QTextEdit();
    gpuDescription->setReadOnly(true);

    QFormLayout *propertiesLayout = new QFormLayout();
    propertiesLayout->setAlignment(Qt::AlignTop);
    propertiesLayout->addRow(tr("&Vendor:"), vendor);
    propertiesLayout->addRow(tr("&Model:"), model);
    propertiesLayout->addRow(tr("&VRAM:"), vram);
    propertiesLayout->addRow(tr("&Base Clock:"), baseClock);
    propertiesLayout->addRow(tr("&Unified Memory:"), unifiedMemory);

    QFormLayout *inputLayout = new QFormLayout();
    inputLayout->setAlignment(Qt::AlignTop | Qt::AlignRight);
    inputLayout->addRow(tr("Name:"), gpuName);
    inputLayout->addRow(tr("Description:"), gpuDescription);

    auto *formsLayout = new QHBoxLayout();
    formsLayout->addLayout(propertiesLayout);
    formsLayout->addLayout(inputLayout);

    mainLayout->addLayout(headerLayout, 1);
    mainLayout->addWidget(gpuImage, 20, Qt::AlignTop);
    mainLayout->addLayout(formsLayout, 100);
    mainLayout->setAlignment(propertiesLayout, Qt::AlignTop);
    this->setStyleSheet("#titleLabel { font-size: 20px}");
}

void StoredDeviceOverview::updateValues(int gpuPosition)
{

    auto *currentGpu = new Gpu(backend.getStoredGpus()[gpuPosition]);
    vendor->setText(QString::fromStdString(currentGpu->get_vendor()));
    model->setText(QString::fromStdString(currentGpu->get_model()));
    vram->setText(QString::number(currentGpu->get_vramCapacity() /
                                  (1024.0 * 1024 * 1024)) +
                  " GiB");
    baseClock->setText(QString::number(currentGpu->get_clockSpeed() / 1000.0) +
                       " GHz");
    unifiedMemory->setText(currentGpu->get_unifiedMemory() ? "TRUE" : "FALSE");
    gpuName->setText(QString::fromStdString(currentGpu->get_name()));
    gpuDescription->setPlainText(
        QString::fromStdString(currentGpu->get_description()));
}
