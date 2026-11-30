#pragma once
#include "device.h"


/**
 * GPU device model that extends common identity and metadata with memory and clock
 * specifications. Scanner-created records may omit user metadata and persisted identifiers.
 */
class Gpu : public Device
{
  public:
    /// Creates a GPU discovered by the scanner, with no name, description, or database
    /// identifier.
    Gpu(std::string vendor, std::string model, bool unifiedMemory, unsigned long long vramCapacity = 0,
        unsigned long long clockSpeed = 0);
    /// Creates a named GPU before it is inserted into persistent storage.
    Gpu(std::string name, std::string description, std::string vendor, std::string model, bool unifiedMemory, unsigned long long vramCapacity = 0,
        unsigned long long clockSpeed = 0);
    /// Creates a GPU record with its database identifier and stored metadata.
    Gpu(int id, std::string name, std::string description, std::string vendor, std::string model, bool unifiedMemory, unsigned long long vramCapacity = 0,
        unsigned long long clockSpeed = 0);
    /// Returns the reported global memory capacity in bytes.
    unsigned long long get_vramCapacity() const;
    /// Returns the reported maximum clock frequency in MHz.
    unsigned long long get_clockSpeed() const;
    /// Reports whether the OpenCL device exposes unified host/device memory.
    bool get_unifiedMemory () const;
    // setters.;
  private:
    /// Reported global memory capacity in bytes.
    unsigned long long m_vramCapacity;
    /// Reported maximum clock frequency in MHz.
    unsigned long long m_clockSpeed;
    /// True when OpenCL reports unified host/device memory.
    bool m_unifiedMemory;
    // TODO: add the remaining fields.
};

