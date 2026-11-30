#include "stored_device_overview.h"
#include "message_dialog.h"
#include "qt_conversions.h"

StoredDeviceOverview::StoredDeviceOverview(Backend &backend,
                                           int &currentGpuIndex,
                                           QWidget *parent)
    : QWidget(parent), backend(backend), m_currentGpuIndex{currentGpuIndex}
{
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);
    deleteButton = new QPushButton("Delete");
    deleteButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    deleteButton->setStyleSheet("background-color: #6dbdd5");
    deleteButton->setMinimumSize(120, 40);
    titleLabel->setObjectName("titleLabel");
    auto *gpuImage = new ImageLabel();
    gpuImage->setImagePixmap(QPixmap(m_gpuImage));
    gpuImage->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(deleteButton);
    model = new QLabel();
    vendor = new QLabel();
    vram = new QLabel();
    baseClock = new QLabel();
    unifiedMemory = new QLabel();
    gpuName = new QLabel();
    gpuDescription = new QTextEdit();
    gpuDescription->setReadOnly(true);
    gpuDescription->setFixedHeight(200);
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
        deleteButton, &QPushButton::clicked, this,
        [this]()
        {
            try
            {
                // Copy the selected record before deletion so the backend receives its persistent ID.
                Gpu gpu = this->backend.getStoredGpus()[m_currentGpuIndex];
                
                // The backend removes both related SQL rows transactionally; notify the parent only
                // after it returns successfully.
                this->backend.deleteGpu(gpu);
                reset();
                // The parent uses this signal to refresh the selector after the database has changed.
                emit gpuDeleted();
                MessageDialog::showInfo(this, "Message",
                                        "The GPU was succesfully deleted.");


            }
            catch (const std::runtime_error &e)
            {
                MessageDialog::showInfo(
                    this, "Message",
                    QString("Could not save the GPU: %1").arg(e.what()));
            }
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
    reset();
}

void StoredDeviceOverview::updateValues(int gpuPosition)
{
    deleteButton->setEnabled(true);
    // Read the selected saved record and format its numeric properties for display.
    auto *currentGpu = new Gpu(backend.getStoredGpus()[gpuPosition]);
    vendor->setText(toQString(currentGpu->get_vendor()));
    model->setText(toQString(currentGpu->get_model()));
    // Convert bytes to GiB for display without changing the persisted capacity.
    vram->setText(toQString(currentGpu->get_vramCapacity() /
                                  (1024.0 * 1024 * 1024)) +
                  " GiB");
    // Convert the stored MHz value to GHz for the label.
    baseClock->setText(toQString(currentGpu->get_clockSpeed() / 1000.0) +
                       " GHz");
    unifiedMemory->setText(currentGpu->get_unifiedMemory() ? "TRUE" : "FALSE");
    gpuName->setText(toQString(currentGpu->get_name()));
    gpuDescription->setPlainText(
        toQString(currentGpu->get_description()));
}

void StoredDeviceOverview::reset(){
    deleteButton->setEnabled(false);
    gpuDescription->setReadOnly(true);
    vendor->setText("-");
    model->setText("-");
    vram->setText("-");
    baseClock->setText("-");
    unifiedMemory->setText("-");
    gpuName->setText("-");
    gpuDescription->setPlainText("-");
}