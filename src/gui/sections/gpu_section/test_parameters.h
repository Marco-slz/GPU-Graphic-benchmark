#pragma once

#include "backend.h"

#include <QtWidgets>

class TestParameters : public QWidget
{
    Q_OBJECT
  public:
    TestParameters(Backend &backend, QWidget *parent = nullptr);
  private:
    Backend &backend;
    const QString m_title = "Test Parameters"; 
};