// Defines the common device model and the GPU-specific property model.
#pragma once
#include <OPENCL/opencl.h>
#include <string>
#include <vector>

class Device
{
  public:
    Device(int id, std::string vendor, std::string model);
    Device(std::string vendor, std::string model);
    Device(std::string vendor, std::string model, std::string name,
           std::string description);
    Device(int id, std::string vendor, std::string model, std::string name,
           std::string description);
    int get_id() const;
    std::string get_model() const;
    std::string get_vendor() const;
    std::string get_name() const;
    std::string get_description() const;
    void set_name(const std::string& name);
    void set_description(const std::string& description);

  private:
    // properties
    int m_id;
    std::string m_model;
    std::string m_vendor;
    std::string m_name;
    std::string m_description;
};
