// message_dialog.h
#pragma once

#include <QMessageBox>
#include <QWidget>

class MessageDialog
{
public:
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
        box.exec();
    }
};