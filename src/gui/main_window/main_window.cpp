#include "main_window.h"

MainWindow::MainWindow(Backend &backend, QWidget *parent)
    : QMainWindow(parent), backend(backend)
{
    // Qt parent ownership keeps the entire central widget tree alive for the lifetime of
    // the window.
    auto *central = new QWidget(this);
    central->setObjectName("central");
    auto *layout = new QHBoxLayout(central);

    sidebar = new Sidebar(central);
    sidebar->setObjectName("sidebar");
    sections = new Sections(backend, central);

    layout->addWidget(sidebar, 0);
    layout->addWidget(sections, 1);
    setCentralWidget(central);

    // Keep navigation decoupled: the sidebar emits intent and the stacked page container
    // performs the change.
    connect(sidebar, &Sidebar::sectionRequested, sections, &Sections::changeSection);
    connect(sidebar, &Sidebar::exitRequested, this, &QWidget::close);
}
