#include "sections.h"

Sections::Sections(Backend &backend, QWidget *parent)
    : QStackedWidget{parent}, backend(backend)
{

    availableGpu = new GpuSection(backend);
    storedGpu = new StoredGpuSection(backend);
    // The insertion order defines the page indexes used by Sidebar navigation.
    this->addWidget(availableGpu);
    this->addWidget(storedGpu);
}

void Sections::changeSection(int section)
{
    this->setCurrentIndex(section);
}
