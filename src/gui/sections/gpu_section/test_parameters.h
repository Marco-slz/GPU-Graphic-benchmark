#pragma once

#include "backend.h"

#include <QtWidgets>

/**
 * Presentation shell for available-GPU benchmark parameters. The current Test button
 * callback is intentionally empty, so this widget does not execute a test yet.
 */
class TestParameters : public QWidget
{
    Q_OBJECT
  public:
    /// Constructs the test-parameter panel.
    TestParameters(Backend &backend, QWidget *parent = nullptr);
  private:
    Backend &backend;
    const QString m_title = "Test Parameters"; 
};