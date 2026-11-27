// Declares the OpenCL-based GPU discovery function.
#pragma once

#include "gpu.h"
#include <iostream>
#include <vector>
#include <stdexcept>


// Return the GPUs found across all available OpenCL platforms.
void scan(std::vector<Gpu>& availableGpus);
