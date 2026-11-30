#include "gpu.h"

// Forward shared identity to Device and initialize only the GPU-specific
// hardware properties for a scanner-created record.
Gpu::Gpu(std::string vendor, std::string model, bool unifiedMemory,
         unsigned long long vramCapacity, unsigned long long clockSpeed)
    : Device{vendor, model}, m_vramCapacity{vramCapacity},
      m_clockSpeed{clockSpeed}, m_unifiedMemory{unifiedMemory}
{
}

Gpu::Gpu(std::string name, std::string description, std::string vendor,
         std::string model, bool unifiedMemory, unsigned long long vramCapacity,
         unsigned long long clockSpeed)
    : Device{vendor, model, name, description}, m_vramCapacity{vramCapacity},
      m_clockSpeed{clockSpeed}, m_unifiedMemory{unifiedMemory}
{
}
Gpu::Gpu(int id, std::string name, std::string description, std::string vendor,
         std::string model, bool unifiedMemory, unsigned long long vramCapacity,
         unsigned long long clockSpeed)
    : Device{id, vendor, model, name, description},
      m_vramCapacity{vramCapacity}, m_clockSpeed{clockSpeed},
      m_unifiedMemory{unifiedMemory}
{
}
unsigned long long Gpu::get_vramCapacity() const { return m_vramCapacity; }
unsigned long long Gpu::get_clockSpeed() const { return m_clockSpeed; }
bool Gpu::get_unifiedMemory() const { return m_unifiedMemory; }

