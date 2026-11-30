#include "memory_bandwidth_benchmark.h"

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace
{

const size_t kMaxBufferBytes = 256u * 1024 * 1024; // upper limit for the test buffer
const size_t kMinBufferBytes = 16u * 1024 * 1024;
const int kCopiesPerBatch = 4;
const double kTransferSeconds = 0.5; // time spent on the write and read checks
const double kMegabyte = 1024.0 * 1024.0;
const double kGigabyte = 1024.0 * 1024.0 * 1024.0;

using Clock = std::chrono::steady_clock;

double secondsSince(Clock::time_point start)
{
    return std::chrono::duration<double>(Clock::now() - start).count();
}

// Turn a failed OpenCL call into a readable exception.
void check(cl_int status, const char *what)
{
    if (status != CL_SUCCESS)
    {
        throw std::runtime_error(std::string("Bandwidth test: ") + what +
                                 " failed (OpenCL error " +
                                 std::to_string(status) + ").");
    }
}

// Owns the OpenCL objects so they are released even if the test throws.
struct Resources
{
    cl_context context = nullptr;
    cl_command_queue queue = nullptr;
    cl_mem bufferA = nullptr;
    cl_mem bufferB = nullptr;

    ~Resources()
    {
        if (bufferA) clReleaseMemObject(bufferA);
        if (bufferB) clReleaseMemObject(bufferB);
        if (queue) clReleaseCommandQueue(queue);
        if (context) clReleaseContext(context);
    }
};

// Remove the trailing NUL characters and spaces OpenCL may leave on a name.
std::string trimmed(std::string text)
{
    while (!text.empty() && (text.back() == '\0' || text.back() == ' '))
    {
        text.pop_back();
    }
    return text;
}

} // namespace

MemoryBandwidthBenchmark::MemoryBandwidthBenchmark(
    cl_device_id device, std::chrono::milliseconds time,
    std::chrono::milliseconds timeInterval)
    : Benchmark{time, timeInterval}, m_device{device}
{
}

std::string MemoryBandwidthBenchmark::name() const { return "Memory Bandwidth"; }

double MemoryBandwidthBenchmark::get_writeSpeed() const { return m_writeSpeed; }
double MemoryBandwidthBenchmark::get_readSpeed() const { return m_readSpeed; }
double MemoryBandwidthBenchmark::get_bufferSize() const { return m_bufferSize; }

void MemoryBandwidthBenchmark::run_test()
{
    if (m_device == nullptr)
    {
        throw std::runtime_error("Bandwidth test: no OpenCL device given.");
    }

    cl_int status;
    Resources cl;

    // Pick a buffer size the device can definitely allocate twice.
    cl_ulong maxAlloc = 0;
    cl_ulong totalMem = 0;
    check(clGetDeviceInfo(m_device, CL_DEVICE_MAX_MEM_ALLOC_SIZE,
                          sizeof(maxAlloc), &maxAlloc, nullptr),
          "reading the maximum allocation size");
    check(clGetDeviceInfo(m_device, CL_DEVICE_GLOBAL_MEM_SIZE,
                          sizeof(totalMem), &totalMem, nullptr),
          "reading the memory size");
    cl_ulong limit = kMaxBufferBytes;
    limit = std::min(limit, maxAlloc);
    limit = std::min(limit, totalMem / 8);
    size_t bytes = static_cast<size_t>(limit);
    bytes &= ~size_t(4095); // round down to a multiple of 4 KB
    if (bytes < kMinBufferBytes)
    {
        throw std::runtime_error(
            "Bandwidth test: the device does not have enough memory.");
    }
    m_bufferSize = bytes / kMegabyte;

    // Create a context, a command queue, and two buffers on the GPU.
    cl.context =
        clCreateContext(nullptr, 1, &m_device, nullptr, nullptr, &status);
    check(status, "creating the context");
    cl.queue = clCreateCommandQueue(cl.context, m_device, 0, &status);
    check(status, "creating the command queue");
    cl.bufferA = clCreateBuffer(cl.context, CL_MEM_READ_WRITE, bytes, nullptr,
                                &status);
    check(status, "allocating the first GPU buffer");
    cl.bufferB = clCreateBuffer(cl.context, CL_MEM_READ_WRITE, bytes, nullptr,
                                &status);
    check(status, "allocating the second GPU buffer");

    // Host-side data: a simple changing pattern, and a place to read back into.
    std::vector<unsigned char> source(bytes);
    for (size_t i = 0; i < bytes; i++)
    {
        source[i] = static_cast<unsigned char>((i * 31u + (i >> 12)) & 0xFF);
    }
    std::vector<unsigned char> readback(bytes, 0);

    // Warm-up: touch both buffers once so the driver really allocates them.
    // This is not timed.
    check(clEnqueueWriteBuffer(cl.queue, cl.bufferA, CL_TRUE, 0, bytes,
                               source.data(), 0, nullptr, nullptr),
          "the warm-up write");
    check(clEnqueueWriteBuffer(cl.queue, cl.bufferB, CL_TRUE, 0, bytes,
                               source.data(), 0, nullptr, nullptr),
          "the warm-up write");
    check(clFinish(cl.queue), "finishing the warm-up");

    // Write speed (host -> GPU).
    {
        double total = 0.0;
        double elapsed = 0.0;
        const Clock::time_point start = Clock::now();
        do
        {
            check(clEnqueueWriteBuffer(cl.queue, cl.bufferA, CL_TRUE, 0, bytes,
                                       source.data(), 0, nullptr, nullptr),
                  "writing to the GPU");
            check(clFinish(cl.queue), "finishing a write");
            total += static_cast<double>(bytes);
            elapsed = secondsSince(start);
        } while (elapsed < kTransferSeconds);
        m_writeSpeed = total / kGigabyte / elapsed;
    }

    // Read speed (GPU -> host).
    {
        double total = 0.0;
        double elapsed = 0.0;
        const Clock::time_point start = Clock::now();
        do
        {
            check(clEnqueueReadBuffer(cl.queue, cl.bufferA, CL_TRUE, 0, bytes,
                                      readback.data(), 0, nullptr, nullptr),
                  "reading from the GPU");
            total += static_cast<double>(bytes);
            elapsed = secondsSince(start);
        } while (elapsed < kTransferSeconds);
        m_readSpeed = total / kGigabyte / elapsed;
    }

    // The data that came back must be the data that was sent.
    if (std::memcmp(source.data(), readback.data(), bytes) != 0)
    {
        throw std::runtime_error(
            "Bandwidth test: data read back from the GPU does not match.");
    }

    // Main measurement: copy between the two GPU buffers. One result is
    // recorded per time interval until the total test time has passed.
    const double testSeconds =
        std::chrono::duration<double>(get_time()).count();
    const double intervalSeconds =
        std::chrono::duration<double>(get_timeInterval()).count();
    bool forward = true;
    const Clock::time_point testStart = Clock::now();
    do
    {
        double total = 0.0;
        double elapsed = 0.0;
        const Clock::time_point sampleStart = Clock::now();
        do
        {
            // Copies are fast, so several are queued before waiting for the
            // GPU to finish them.
            for (int i = 0; i < kCopiesPerBatch; i++)
            {
                cl_mem from = forward ? cl.bufferA : cl.bufferB;
                cl_mem to = forward ? cl.bufferB : cl.bufferA;
                check(clEnqueueCopyBuffer(cl.queue, from, to, 0, 0, bytes, 0,
                                          nullptr, nullptr),
                      "copying inside the GPU");
                forward = !forward;
            }
            check(clFinish(cl.queue), "finishing a copy");
            total += static_cast<double>(bytes) * kCopiesPerBatch;
            elapsed = secondsSince(sampleStart);
        } while (elapsed < intervalSeconds);
        add_result(total / kGigabyte / elapsed);
    } while (secondsSince(testStart) < testSeconds);
}

cl_device_id findGpuDevice(const std::string &model)
{
    const std::string wanted = trimmed(model);

    cl_uint numPlatforms = 0;
    if (clGetPlatformIDs(0, nullptr, &numPlatforms) != CL_SUCCESS ||
        numPlatforms == 0)
    {
        return nullptr;
    }
    std::vector<cl_platform_id> platforms(numPlatforms);
    if (clGetPlatformIDs(numPlatforms, platforms.data(), nullptr) != CL_SUCCESS)
    {
        return nullptr;
    }

    for (cl_platform_id platform : platforms)
    {
        cl_uint numDevices = 0;
        if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 0, nullptr,
                           &numDevices) != CL_SUCCESS ||
            numDevices == 0)
        {
            continue;
        }
        std::vector<cl_device_id> devices(numDevices);
        if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, numDevices,
                           devices.data(), nullptr) != CL_SUCCESS)
        {
            continue;
        }

        for (cl_device_id device : devices)
        {
            size_t size = 0;
            if (clGetDeviceInfo(device, CL_DEVICE_NAME, 0, nullptr, &size) !=
                    CL_SUCCESS ||
                size == 0)
            {
                continue;
            }
            std::string deviceName(size, '\0');
            if (clGetDeviceInfo(device, CL_DEVICE_NAME, size, deviceName.data(),
                                nullptr) != CL_SUCCESS)
            {
                continue;
            }
            if (trimmed(deviceName) == wanted)
            {
                return device;
            }
        }
    }
    return nullptr;
}
