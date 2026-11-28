#pragma once

#include "backend.h"

#include <QtWidgets>

class TestResults : public QWidget
{
    Q_OBJECT
  public:
    TestResults(Backend &backend, QWidget *parent = nullptr);
  private:
    Backend &backend;
    const QString m_title = "Test Parameters"; 
};