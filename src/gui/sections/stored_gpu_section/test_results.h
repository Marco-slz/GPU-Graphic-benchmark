#pragma once

#include "backend.h"

#include <QtWidgets>
#include "benchmark_test.h"
/**
 * Presentation shell for results associated with a saved GPU. The current Test button
 * callback is empty and does not run a benchmark.
 */
class TestResults : public QWidget
{
    Q_OBJECT
  public:
    /// Constructs the stored-GPU test panel.
    TestResults(Backend &backend, QWidget *parent = nullptr);
  private:
    Backend &backend;
    const QString m_title = "Test Results."; 
    QGroupBox* benchmarkResults(const BenchmarkTest& benchmark);
    void updateValues(const BenchmarkTest &benchmark);
};