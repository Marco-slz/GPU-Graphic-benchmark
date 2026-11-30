#pragma once

#include "backend.h"

#include <QtWidgets>
#include "benchmark_test.h"
#include "sphere_test_result.h"
/**
 * Presentation shell for results associated with a saved GPU and sphere stress tests.
 */
class TestResults : public QWidget
{
    Q_OBJECT
  public:
    /// Constructs the stored-GPU test panel.
    TestResults(Backend &backend, QWidget *parent = nullptr);
    void updateSphereResults(const SphereTestSummary &summary);
    void loadForGpu(const std::string &gpuModel = "");
  private:
    Backend &backend;
    const QString m_title = "Test Results";
    QLabel *m_sphereMetaLabel = nullptr;
    QGroupBox* benchmarkResults(const BenchmarkTest& benchmark);
    void updateValues(const BenchmarkTest &benchmark);
};