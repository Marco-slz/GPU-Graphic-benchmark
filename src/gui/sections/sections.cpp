// Creates the available content pages and selects a page when requested.
#include "sections.h"

Sections::Sections(Backend &backend, QWidget *parent)
    : QStackedWidget{parent}, backend(backend)
{

    availableGpu = new GpuSection(backend);
    // Register the GPU page and a temporary placeholder page in the stack.
    storedGpu = new StoredGpuSection(backend);
    this->addWidget(availableGpu);
    this->addWidget(storedGpu);
}

void Sections::changeSection(int section)
{
    // Show the page at the requested stack index.
    this->setCurrentIndex(section);
}
