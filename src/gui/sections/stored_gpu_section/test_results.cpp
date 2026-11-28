#include "test_results.h"


TestResults::TestResults(Backend &backend, QWidget *parent)
    : QWidget(parent), backend(backend)
{

    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    
    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);
    auto *testButton = new QPushButton("Test");
    testButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    testButton->setStyleSheet("background-color: #6dbdd5");
    titleLabel->setObjectName("titleLabel");

    headerLayout->addWidget(titleLabel, 1, Qt::AlignTop);
    headerLayout->addWidget(testButton, 1, Qt::AlignTop);


    mainLayout->addLayout(headerLayout, 1);
    this->setStyleSheet("#titleLabel { font-size: 20px}");

    connect(testButton, &QPushButton::clicked, this,
        // Reserved callback for future result retrieval; it intentionally performs no work in
        // the current application.
        [this]() {
            
    });
}