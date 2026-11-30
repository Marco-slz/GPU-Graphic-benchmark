#pragma once

#include <QWidget>
#include <QString>
#include "SphereWidget.h"

class Backend; // Keep your existing Backend include if you already have one

class TestParameters : public QWidget {
    Q_OBJECT

public:
    explicit TestParameters(Backend &backend, QWidget *parent = nullptr);

private:
    Backend &backend;
    QString m_title = "Test Parameters"; // Keep your existing m_title initialization
    SphereWidget *m_sphereWidget = nullptr;
};
