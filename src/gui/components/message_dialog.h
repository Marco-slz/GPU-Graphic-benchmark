#pragma once

#include <QMessageBox>
#include <QWidget>

/**
 * Stateless helper for displaying consistently styled, modal informational dialogs.
 */
class MessageDialog
{
public:
    /// Shows an informational QMessageBox using the supplied parent, title, and message.
    /// exec() blocks until the user dismisses the dialog.
    static void showInfo(QWidget* parent,
                         const QString& title,
                         const QString& text)
    {
        QMessageBox box(parent);
        box.setWindowTitle(title);
        box.setText(text);
        box.setIcon(QMessageBox::Information);
        box.setStandardButtons(QMessageBox::Ok);
        box.setStyleSheet(
            "QMessageBox{border-image: url(:/images/dialog-background) 0 0 0 0 stretch stretch;}"
            "QMessageBox { background-color: #1e1e2e; }"
            "QLabel { color: white; font-size: 14px; }"
            "QPushButton { background-color: #4c8bf5; color: white; "
            "padding: 6px 16px; border-radius: 4px; }"
            "QPushButton:hover { background-color: #3674d9; }"
        );
        // Use a modal dialog so the message remains visible until the user acknowledges it.
        box.exec();
    }
};