#pragma once

#include "sections.h"
#include <QtWidgets>
/**
 * Icon-based navigation control. It reports requested page indexes and exit actions through
 * signals rather than manipulating the main window directly.
 */
class Sidebar : public QWidget
{
    Q_OBJECT
  public:
    /// Creates the navigation buttons and connects their user actions to the public
    /// signals.
    Sidebar(QWidget *parent = nullptr);
  signals:
    /// Emitted when a navigation action requests a page; the index must correspond to a
    /// page in Sections.
    void sectionRequested(int index);
    /// Emitted when the user activates the exit control.
    void exitRequested();

  private:
    int width = 60;
    std::string color = "gray";
    /// Creates a styled icon button with a tooltip label; the caller places it in the
    /// sidebar layout.
    QPushButton *addButtons(const QString address, const QString label);
};
