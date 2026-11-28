#pragma once
#include <OPENCL/opencl.h>
#include <string>
#include <vector>

/**
 * Common identity and user metadata for a hardware device. Constructors without an ID
 * represent transient records; constructors with an ID represent records loaded from
 * persistent storage.
 */
class Device
{
  public:
    /// Builds a device record with an existing identifier and vendor/model fields.
    Device(int id, std::string vendor, std::string model);
    /// Builds a newly scanned device before it has user metadata or a database identifier.
    Device(std::string vendor, std::string model);
    /// Builds a device with user metadata and no persisted identifier.
    Device(std::string vendor, std::string model, std::string name,
           std::string description);
    /// Builds a complete device record loaded from persistent storage.
    Device(int id, std::string vendor, std::string model, std::string name,
           std::string description);
    /// Returns the persistent record identifier.
    int get_id() const;
    /// Returns the hardware model string.
    std::string get_model() const;
    /// Returns the hardware vendor string.
    std::string get_vendor() const;
    /// Returns the user-defined display name.
    std::string get_name() const;
    /// Returns the user-provided description.
    std::string get_description() const;
    /// Sets a required, non-whitespace name of at most 50 bytes; throws
    /// std::invalid_argument otherwise.
    void set_name(const std::string& name);
    /// Sets an optional description; throws std::invalid_argument for whitespace-only text
    /// or values over 500 bytes.
    void set_description(const std::string& description);

  private:
    /// Persistent database key; meaningful for records constructed with an ID.
    int m_id;
    /// Hardware model reported by OpenCL or loaded from storage.
    std::string m_model;
    /// Hardware vendor reported by OpenCL or loaded from storage.
    std::string m_vendor;
    /// User-defined display name validated by set_name.
    std::string m_name;
    /// Optional user-provided description validated by set_description.
    std::string m_description;
};
