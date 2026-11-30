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

    auto *detailLabel = new QLabel("Mesh Detail: 12", this);
    auto *detailSlider = new QSlider(Qt::Horizontal, this);
    detailSlider->setRange(1, 200);
    detailSlider->setValue(12);
    detailSlider->setMinimumHeight(26);

    auto *stressLabel = new QLabel("GPU Stress: 4x", this);
    auto *stressSlider = new QSlider(Qt::Horizontal, this);
    stressSlider->setRange(1, 50);
    stressSlider->setValue(4);
    stressSlider->setMinimumHeight(26);

    connect(detailSlider, &QSlider::valueChanged, this, [detailLabel](int val) {
        detailLabel->setText(QString("Mesh Detail: %1").arg(val));
    });
    connect(stressSlider, &QSlider::valueChanged, this, [stressLabel](int val) {
        stressLabel->setText(QString("GPU Stress: %1x").arg(val));
    });

    mainLayout->addLayout(headerLayout, 0);
    mainLayout->addWidget(placeholder, 1);
    mainLayout->addWidget(detailLabel, 0);
    mainLayout->addWidget(detailSlider, 0);
    mainLayout->addWidget(stressLabel, 0);
    mainLayout->addWidget(stressSlider, 0);

    this->setStyleSheet("#titleLabel { font-size: 20px; }");

    connect(testButton, &QPushButton::clicked, this, [this, mainLayout, placeholder, testButton, detailSlider, stressSlider]() {
        if (!m_sphereWidget) {
            // Start: create the OpenGL widget and apply current detail & GPU stress levels
            m_sphereWidget = new SphereWidget(this);
            m_sphereWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            m_sphereWidget->setDetail(detailSlider->value());
            m_sphereWidget->setStressLevel(stressSlider->value());

            connect(detailSlider, &QSlider::valueChanged, m_sphereWidget, &SphereWidget::setDetail);
            connect(stressSlider, &QSlider::valueChanged, m_sphereWidget, &SphereWidget::setStressLevel);

            mainLayout->replaceWidget(placeholder, m_sphereWidget);
            placeholder->hide();
            testButton->setText("Stop Test");
        } else {
            // Stop: capture collected metrics, persist/emit them, and free GPU resources
            SphereTestSummary summary = m_sphereWidget->buildTestSummary();

            mainLayout->replaceWidget(m_sphereWidget, placeholder);
            placeholder->show();

            m_sphereWidget->deleteLater();
            m_sphereWidget = nullptr;
            testButton->setText("Test");

            if (summary.valid) {
                emit sphereTestFinished(summary);
            }
        }
    });
}
