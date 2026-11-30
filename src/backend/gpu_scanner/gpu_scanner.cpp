#include "gpu_scanner.h"
#include "qt_conversions.h"
// Start with an empty result so a failed or empty scan cannot leave stale GPUs visible.
void scan(std::vector<Gpu>& availableGpus)
{
    availableGpus.clear();
    cl_int success;

    cl_uint pNumEntries = 0;
    cl_uint numPlatforms;
    // OpenCL uses a two-call enumeration pattern: first obtain the count, then allocate
    // storage for the platform handles.
    success = clGetPlatformIDs(0, NULL, &numPlatforms);
    if (success != CL_SUCCESS)
    {
        throw std::runtime_error("Failed to retrieve OpenCL platforms.");
    }
    pNumEntries = numPlatforms;
    std::vector<cl_platform_id> platforms(numPlatforms);
    success = clGetPlatformIDs(numPlatforms, platforms.data(), nullptr);
    if (success != CL_SUCCESS)
    {
        throw std::runtime_error("Failed to retrieve OpenCL platforms.");
    }
    std::vector<cl_device_id> deviceIDs;
    for (cl_uint i = 0; i < pNumEntries; i++)
    {
        cl_uint dNumEntries = 0;
        cl_uint numDevices;
        success = clGetDeviceIDs(platforms[i], CL_DEVICE_TYPE_GPU, dNumEntries,
                                 NULL, &numDevices);
        // A platform without GPU devices is a normal discovery result, so continue with the
        // next platform.
        if (success == CL_DEVICE_NOT_FOUND)
        {
            continue;
        }
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        dNumEntries = numDevices;
        std::vector<cl_device_id> platformDeviceIDs(dNumEntries);
        success = clGetDeviceIDs(platforms[i], CL_DEVICE_TYPE_GPU, dNumEntries,
                                 platformDeviceIDs.data(), nullptr);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        deviceIDs.insert(deviceIDs.end(), platformDeviceIDs.begin(),
                         platformDeviceIDs.end());
    }

    // Read properties independently for every GPU handle collected across all platforms.
    for (size_t i = 0; i < deviceIDs.size(); i++)
    {

        size_t paramSize;
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_NAME, 0, nullptr,
                                  &paramSize);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        // Allocate the exact buffer size reported by OpenCL; the returned C string includes a
        // trailing NUL byte.
        std::string gpuModel(paramSize, '\0');
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_NAME, paramSize,
                                  gpuModel.data(), nullptr);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        // Remove OpenCL’s terminating NUL so the model is stored as a normal std::string.
        gpuModel.pop_back();
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_VENDOR, 0, nullptr,
                                  &paramSize);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        std::string gpuVendor(paramSize, '\0');
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_VENDOR, paramSize,
                                  gpuVendor.data(), nullptr);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        gpuVendor.pop_back();
        cl_ulong vram;
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_GLOBAL_MEM_SIZE,
                                  sizeof(vram), &vram, nullptr);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        cl_uint clockSpeed;
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_MAX_CLOCK_FREQUENCY,
                                  sizeof(clockSpeed), &clockSpeed, nullptr);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        cl_bool unified;
        success = clGetDeviceInfo(deviceIDs[i], CL_DEVICE_HOST_UNIFIED_MEMORY, sizeof(unified),
                        &unified, NULL);
        if (success != CL_SUCCESS)
        {
            throw std::runtime_error("Failed to retrieve OpenCL platforms.");
        }
        // Store the raw OpenCL measurements and normalize the boolean flag; presentation code
        // applies human-readable units.
        availableGpus.push_back({gpuVendor, gpuModel, (unified == CL_TRUE), vram, clockSpeed});
    }
}
