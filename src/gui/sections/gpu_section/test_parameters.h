#pragma once

#include <QWidget>
#include <QString>
#include "SphereWidget.h"
#include "sphere_test_result.h"

class Backend;

class TestParameters : public QWidget {
    Q_OBJECT

public:
    explicit TestParameters(Backend &backend, QWidget *parent = nullptr);

signals:
    void sphereTestFinished(const SphereTestSummary &summary);

private:
    Backend &backend;
    QString m_title = "Test Parameters";
    SphereWidget *m_sphereWidget = nullptr;
};
