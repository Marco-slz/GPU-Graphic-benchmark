#include "backend.h"
#include "database_management.h"
#include "gpu_scanner.h"
#include "main_window.h"
#include <QSurfaceFormat>
#include <QtWidgets>
#include <iostream>

int main(int argc, char *argv[])
{
    // Disable VSync globally so the OpenGL stress test is not capped to display refresh.
    QSurfaceFormat defaultFmt;
    defaultFmt.setSwapInterval(0);
    QSurfaceFormat::setDefaultFormat(defaultFmt);

    // Create the Qt application before any widgets; Backend setup completes
    // before the main window receives the service reference.
    QApplication a(argc, argv);
    Backend backend;
    a.setStyle("Fusion");
    qApp->setStyleSheet(
        "* {border-radius: 4px}"
        "QWidget#central { background-image: url(:/images/background) }"
        "Sidebar#sidebar {background-color: rgba(58, 60, 63, 0.56)}"
        "Sidebar QPushButton {background-color: rgb(169, 171, 173)}"
        "QLabel{color : rgb(241, 245, 249)}"
        "QTextEdit { background-color: white; color: black; }"
        "QLineEdit { background-color: white; color: black; }" 
        "QScrollArea { background: transparent; border: none; }"
        // "*{"
        // "background-color: rgba(58, 60, 63, 0.56);"
        // "border-width: 1px;"
        // "border-style: solid;"
        // "border-color: rgb(10, 81, 186);}"
    );
    // The stack lifetime order ensures the borrowed Backend outlives the window
    // and its child widgets.
    MainWindow w(backend);
    w.showFullScreen();
    w.show();

    // Hand control to Qt’s event loop, which dispatches user input and queued
    // widget events until the application exits.
    return a.exec();
}
