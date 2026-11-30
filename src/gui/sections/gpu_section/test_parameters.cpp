#include "test_parameters.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>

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
    headerLayout->addWidget(testButton, 0, Qt::AlignTop);

    // Empty spacer widget holds the layout open when the sphere is not running
    auto *placeholder = new QWidget(this);
    placeholder->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto *detailSlider = new QSlider(Qt::Horizontal, this);
    detailSlider->setRange(1, 25);
    detailSlider->setValue(4);
    detailSlider->setMinimumHeight(30);

    mainLayout->addLayout(headerLayout, 0);
    mainLayout->addWidget(placeholder, 1);
    mainLayout->addWidget(detailSlider, 0);

    this->setStyleSheet("#titleLabel { font-size: 20px; }");

    connect(testButton, &QPushButton::clicked, this, [this, mainLayout, placeholder, detailSlider]() {
        if (!m_sphereWidget) {
            // Start: create the OpenGL widget and match the current slider value
            m_sphereWidget = new SphereWidget(this);
            m_sphereWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            m_sphereWidget->setDetail(detailSlider->value());

            connect(detailSlider, &QSlider::valueChanged, m_sphereWidget, &SphereWidget::setDetail);

            mainLayout->replaceWidget(placeholder, m_sphereWidget);
            placeholder->hide();
        } else {
            // Stop: remove and destroy the OpenGL widget to free all GPU resources
            mainLayout->replaceWidget(m_sphereWidget, placeholder);
            placeholder->show();

            m_sphereWidget->deleteLater();
            m_sphereWidget = nullptr;
        }
    });
}
