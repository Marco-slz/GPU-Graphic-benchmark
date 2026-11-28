#pragma once

#include "sections.h"
#include "backend.h"
#include "sidebar.h"
#include <QtWidgets>

/**
 * Top-level window that owns the navigation and page stack through Qt parent-child
 * ownership. The Backend is borrowed and must outlive this window.
 */
class MainWindow : public QMainWindow
{
  public:
      /// Creates the main navigation shell using an externally owned Backend.
      MainWindow(Backend &backend, QWidget *parent = nullptr);
  private:
    Backend &backend;
    Sidebar *sidebar;
    Sections *sections;
};
