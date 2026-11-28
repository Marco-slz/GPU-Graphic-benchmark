#pragma once

#include "gpu.h"
#include <iostream>
#include <vector>
#include <stdexcept>


/// Clears and repopulates the output vector with GPU devices across all OpenCL
/// platforms. Throws std::runtime_error if a required OpenCL query fails.
void scan(std::vector<Gpu>& availableGpus);
