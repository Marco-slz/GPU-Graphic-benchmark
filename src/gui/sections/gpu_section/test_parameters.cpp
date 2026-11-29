#include "test_parameters.h"


TestParameters::TestParameters(Backend &backend, QWidget *parent)
    : QWidget(parent), backend(backend)
{

    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    
    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);
    auto *testButton = new QPushButton("Test");
    testButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    testButton->setMinimumSize(120, 40);
    testButton->setStyleSheet("background-color: #6dbdd5");
    titleLabel->setObjectName("titleLabel");

    headerLayout->addWidget(titleLabel, 1, Qt::AlignTop);
    headerLayout->addWidget(testButton, 1, Qt::AlignTop);


    mainLayout->addLayout(headerLayout, 1);

    field1 = new Slider("field1", 0, 100, 1, 0);
    field2 = new Slider("field2", 0, 100, 1, 0);
    field3 = new Slider("field3", 0, 100, 1, 0);

    auto* sliderLayout = new QVBoxLayout();
    sliderLayout->addWidget(field1, 1);
    sliderLayout->addWidget(field2, 1);
    sliderLayout->addWidget(field3, 1);
    
    mainLayout->addLayout(sliderLayout, 1);

    this->setStyleSheet("#titleLabel { font-size: 20px}");

    connect(testButton, &QPushButton::clicked, this,
        // Reserved callback for future benchmark execution; it intentionally performs no work
        // in the current application.
        [this]() {
            
    });
}