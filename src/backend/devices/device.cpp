#include "device.h"
#include <stdexcept>
Device::Device(int id, std::string vendor, std::string model)
    : m_id{id}, m_vendor{vendor}, m_model{model}
{
}

Device::Device(std::string vendor, std::string model)
    : m_vendor{vendor}, m_model{model}
{
}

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
int Device::get_id() const { return m_id; }
std::string Device::get_model() const { return m_model; }
std::string Device::get_vendor() const { return m_vendor; }
std::string Device::get_name() const { return m_name; }
std::string Device::get_description() const { return m_description; }
// The predicate rejects both an empty/all-whitespace value and values beyond the user-
// name limit before mutating the object.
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
// An empty description is allowed; whitespace-only nonempty text is rejected so it is
// not stored as visually blank metadata.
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
