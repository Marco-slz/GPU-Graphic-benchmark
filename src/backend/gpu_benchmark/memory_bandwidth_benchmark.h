#pragma once
#include "benchmark.h"
#include "device.h"

#include <chrono>
#include <string>

/**
 * Measures how fast data moves through a GPU's memory using OpenCL.
 *
 * The benchmark result (min/max/avg from Benchmark) is the GPU-to-GPU copy
 * speed in GB/s: one sample is recorded every time interval until the test
 * time has passed. Host-to-GPU write speed and GPU-to-host read speed are
 * measured once at the start and are available through their own getters.
 */
class MemoryBandwidthBenchmark : public Benchmark
{
  public:
    /// Prepares a bandwidth benchmark for one OpenCL device. Nothing runs
    /// until run() is called.
    MemoryBandwidthBenchmark(cl_device_id device, std::chrono::milliseconds time,
                             std::chrono::milliseconds timeInterval);
    std::string name() const override;

    /// Host RAM -> GPU memory speed in GB/s.
    double get_writeSpeed() const;
    /// GPU memory -> host RAM speed in GB/s.
    double get_readSpeed() const;
    /// Size of the buffer that was transferred, in MB.
    double get_bufferSize() const;

  protected:
    /// Runs the measurement. Throws std::runtime_error if an OpenCL call fails.
    void run_test() override;

  private:
    cl_device_id m_device;
    double m_writeSpeed{};
    double m_readSpeed{};
    double m_bufferSize{};
};

/// Returns the OpenCL GPU whose device name matches the given model string
/// (the value stored in Gpu::get_model()). Returns nullptr if none matches.
cl_device_id findGpuDevice(const std::string &model);
