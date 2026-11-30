#include "slider.h"
#include "qt_conversions.h"
#include <QHBoxLayout>
#include <stdexcept>

Slider::Slider(const QString& name,
               int minimum,
               int maximum,
               int step,
               int initialValue,
               QWidget* parent)
    : QWidget(parent)
{
    if (minimum > maximum || step <= 0 ||
        initialValue < minimum || initialValue > maximum) {
        throw std::invalid_argument("Invalid slider configuration.");
    }

    auto* nameLabel = new QLabel(name, this);
    m_slider = new QSlider(Qt::Horizontal, this);
    m_valueLabel = new QLabel(toQString(initialValue), this);

    m_slider->setRange(minimum, maximum);
    m_slider->setSingleStep(step);
    m_slider->setValue(initialValue);
    m_slider->setStyleSheet(R"(
        QSlider::groove:horizontal {
            height: 8px;
            background: #44515f;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            width: 16px;
            margin: -5px 0;
            background: #6dbdd5;
            border-radius: 8px;
        }
    )");

    auto* layout = new QHBoxLayout(this);
    layout->addWidget(nameLabel);
    layout->addWidget(m_slider, 1);
    layout->addWidget(m_valueLabel);

    connect(m_slider, &QSlider::valueChanged, this,
            [this](int newValue) {
                m_valueLabel->setText(toQString(newValue));
            });
}

int Slider::value() const
{
    return m_slider->value();
}