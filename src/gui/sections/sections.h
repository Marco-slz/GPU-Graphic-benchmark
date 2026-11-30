#pragma once
#include "gpu_section.h"
#include "stored_gpu_section.h"
#include "backend.h"
#include <QtWidgets>

/**
 * Stacked host for the available-GPU and stored-GPU pages. The page indexes used by
 * changeSection must match the order in which the pages are added.
 */
class Sections : public QStackedWidget
{
    Q_OBJECT
  public:
    /// Constructs both page widgets with the borrowed Backend reference.
    Sections(Backend &backend, QWidget *parent = nullptr);
    /// Selects the stacked page at the supplied index.
    void changeSection(int section);

  private:
    Backend &backend;
    /// Page at stack index zero for discovered hardware.
    GpuSection *availableGpu;
    /// Page at stack index one for persisted hardware.
    StoredGpuSection* storedGpu;
     /// Page at stack index two for running the memory bandwidth benchmark.
    StatisticsSection* statistics;
};
