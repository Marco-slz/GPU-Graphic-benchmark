// Builds the GPU details heading from labels, icons, and nested layouts.
#include "stored_section_header.h"


StoredHeader::StoredHeader(Backend &backend, int& currentGpuIndex, QWidget *parent)
    : QWidget(parent), backend(backend), m_currentGpuIndex{currentGpuIndex}
{
    // Permit the widget's background to be styled through Qt stylesheets.
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QHBoxLayout(this);

    rightLayout = new QVBoxLayout();
    auto *leftLayout = new QVBoxLayout();

    // Create labels and image widgets for the heading's content.
    auto *titleLabel = new QLabel(m_title);
    titleLabel->setObjectName("titleLabel");
    auto *descriptionLabel = new QLabel(m_description);
    descriptionLabel->setObjectName("descriptionLabel");
    m_gpuName = new QLabel("");
    m_gpuName->setObjectName("gpuName");
    auto *sectionIcon = new ImageLabel(this);
    sectionIcon->setImagePixmap(QPixmap(m_sectionIcon));
    sectionIcon->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    m_vendorLogo = new ImageLabel();
    m_vendorLogo->setImagePixmap(QPixmap(""));
    // Place the section icon beside left-aligned text and right-aligned
    // branding.
    mainLayout->addWidget(sectionIcon, 1);
    mainLayout->addLayout(leftLayout, 10);
    mainLayout->setAlignment(leftLayout, Qt::AlignLeft);
    mainLayout->addLayout(rightLayout, 1);
    mainLayout->setAlignment(rightLayout, Qt::AlignRight);

    leftLayout->addWidget(titleLabel, 1, Qt::AlignLeft | Qt::AlignTop);
    leftLayout->addWidget(descriptionLabel, 2, Qt::AlignLeft | Qt::AlignTop);

    rightLayout->addWidget(m_vendorLogo, 1);
    rightLayout->addWidget(m_gpuName, 3);

    this->setStyleSheet("#titleLabel { font-size: 40px}"
                        "#gpuName {font-size: 20px}"
                        "#descriptionLabel {font-size: 15px}");
}

void StoredHeader::updateValues(int gpuPosition){

    auto* currentGpu = new Gpu(backend.getStoredGpus()[gpuPosition]);
    m_gpuName->setText(QString::fromStdString(currentGpu->get_model()));

    std::string gpuVendor = currentGpu->get_vendor();
    std::transform(gpuVendor.begin(), gpuVendor.end(), gpuVendor.begin(),
    [](unsigned char c) {
        return std::tolower(c);
    });
    for(std::string logo : logos){
        if(gpuVendor.find(logo) != std::string::npos){
            m_vendorLogo->setImagePixmap(QPixmap(QString(":/images/") + QString::fromStdString(logo)));
            break;
        }
    }
    rightLayout->setStretchFactor(m_vendorLogo, 100);
    rightLayout->setStretchFactor(m_gpuName, 1);
}
