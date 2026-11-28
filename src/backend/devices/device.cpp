// Implements construction and read access for device and GPU model objects.
#include "device.h"
#include <stdexcept>
// Construct a device with an explicit identifier and descriptive fields.
Device::Device(int id, std::string vendor, std::string model)
    : m_id{id}, m_vendor{vendor}, m_model{model}
{
}

// Construct a device when an identifier is not supplied.
Device::Device(std::string vendor, std::string model)
    : m_vendor{vendor}, m_model{model}
{
}
// Construct a GPU with identity, memory, clock, bandwidth, and power data.

Device::Device(std::string vendor, std::string model, std::string name,
               std::string description)
    : m_vendor{vendor}, m_model{model}, m_name{name}, m_description{description}
{
}
Device::Device(int id, std::string vendor, std::string model, std::string name,
               std::string description)
    : m_id{id}, m_vendor{vendor}, m_model{model}, m_name{name},
      m_description{description}
{
}
// Accessors expose stored device and GPU properties without modifying them.
int Device::get_id() const { return m_id; }
std::string Device::get_model() const { return m_model; }
std::string Device::get_vendor() const { return m_vendor; }
std::string Device::get_name() const { return m_name; }
std::string Device::get_description() const { return m_description; }
void Device::set_name(const std::string &name)
{
    if (name.find_first_not_of(" \t\n\r") == std::string::npos ||
        name.size() > 50)
    {
        throw std::invalid_argument(
            "Name is required and must be shorter than 50 characters.");
    }
    m_name = name;
}
void Device::set_description(const std::string &description)
{
    if ((!description.empty() &&
         description.find_first_not_of(" \t\n\r") == std::string::npos) ||
        description.size() > 500)
    {
        throw std::invalid_argument("Nonempty description is required and must "
                                    "be shorter than 500 characters.");
    }
    m_description = description;
}
