#include "device_overview.h"
#include "message_dialog.h"
#include <stdexcept>

DeviceOverview::DeviceOverview(Backend &backend, int &currentGpuIndex,
                               QWidget *parent)
    : QWidget(parent), backend(backend), m_currentGpuIndex{currentGpuIndex}
{
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);
    saveButton = new QPushButton("Save");
    saveButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    saveButton->setStyleSheet("background-color: #6dbdd5");
    saveButton->setEnabled(false);
    saveButton->setMinimumSize(120, 40);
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
    gpuName = new QLineEdit();
    gpuName->setReadOnly(true);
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

    connect(
        saveButton, &QPushButton::clicked, this,
        [this]()
        {
            try
            {
                // Copy the selected scanner result so the user’s metadata is applied to a value that
                // can be validated and persisted.
                Gpu gpu = this->backend.getAvailableGpus()[m_currentGpuIndex];
                // Run domain validation before attempting database writes; invalid metadata is handled
                // separately below.
                gpu.set_name(gpuName->text().toStdString());
                gpu.set_description(
                    gpuDescription->toPlainText().toStdString());
                // Persistence is transactional in DatabaseManager, so success here means both device
                // and property rows were committed.
                this->backend.storeGpu(gpu);

                MessageDialog::showInfo(this, "Message",
                                        "The GPU was succesfully saved.");

                saveButton->setEnabled(false);
                gpuName->setReadOnly(true);
                gpuDescription->setReadOnly(true);
            }
            // Report database and service failures without closing the window or leaving the form
            // disabled.
            catch (const std::runtime_error &e)
            {
                MessageDialog::showInfo(
                    this, "Message",
                    QString("Could not save the GPU: %1").arg(e.what()));
            }
            // Validation errors are presented separately so users can correct the form fields.
            catch (const std::invalid_argument &e)
            {
                MessageDialog::showInfo(
                    this, "Error",
                    "invalid input\n"
                    "Name is required and must be shorter than 50 characters. "
                    "Description is required and must be shorter than 500 "
                    "characters.");
            }
        });
}

void DeviceOverview::updateValues(int gpuPosition)
{
    gpuName->clear();
    gpuDescription->clear();
    saveButton->setEnabled(true);
    gpuName->setReadOnly(false);
    gpuDescription->setReadOnly(false);
    // Format display values from the selected GPU while keeping the underlying scanner
    // record unchanged.
    auto *currentGpu = new Gpu(backend.getAvailableGpus()[gpuPosition]);
    vendor->setText(QString::fromStdString(currentGpu->get_vendor()));
    model->setText(QString::fromStdString(currentGpu->get_model()));
    // Convert bytes to GiB only for display; the stored model retains the raw OpenCL
    // capacity.
    vram->setText(QString::number(currentGpu->get_vramCapacity() /
                                  (1024.0 * 1024 * 1024)) +
                  " GiB");
    // Convert the reported MHz value to GHz for the label.
    baseClock->setText(QString::number(currentGpu->get_clockSpeed() / 1000.0) +
                       " GHz");
    unifiedMemory->setText(currentGpu->get_unifiedMemory() ? "TRUE" : "FALSE");
}
