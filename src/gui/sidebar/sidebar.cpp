#include "sidebar.h"

Sidebar::Sidebar(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);

    setFixedWidth(76);
    auto *gpu_button = addButtons(":/icons/gpu", "GPUs");
    auto *settings_button = addButtons(":/icons/storage", "Stored GPUs");
    auto *statistics_button = addButtons(":/icons/statistics", "Statistics");
    auto *exit_button = addButtons(":/icons/exit", "Exit");
    auto *layout = new QVBoxLayout(this);
    layout->setObjectName("sidebarButtons");
    layout->addStretch();
    layout->addStretch();
    // Stretch spacers distribute the navigation controls vertically within the fixed-width
    // rail.
    layout->addWidget(gpu_button);
    layout->addStretch();
    layout->addWidget(settings_button);
    layout->addStretch();
    layout->addWidget(statistics_button);
    layout->addStretch();
    layout->addStretch();
    layout->addWidget(exit_button);

    // Translate individual button clicks into the page indexes expected by Sections.
    connect(gpu_button, &QPushButton::clicked, this,
            [this]() { emit sectionRequested(0); });
    connect(settings_button, &QPushButton::clicked, this,
            [this]() { emit sectionRequested(1); });
    connect(statistics_button, &QPushButton::clicked, this,
            [this]() { emit sectionRequested(2); });
    connect(exit_button, &QPushButton::clicked, this,
            [this]() { emit exitRequested(); });
}

QPushButton *Sidebar::addButtons(const QString address, const QString label)
{
    auto *button = new QPushButton(QIcon(address), "", this);
    button->setStyleSheet("background-color: #6dbdd5");
    button->setIconSize(QSize(54, 54));
    button->setToolTip(label);
    return button;
}
