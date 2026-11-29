#pragma once

#include <QLabel>
#include <QSlider>
#include <QString>
#include <QWidget>

class Slider : public QWidget
{
public:
    explicit Slider(const QString& name,
                    int minimum,
                    int maximum,
                    int step,
                    int initialValue,
                    QWidget* parent = nullptr);

    int value() const;

private:
    QSlider* m_slider;
    QLabel* m_valueLabel;
};