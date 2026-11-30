#pragma once

#include "benchmark_test.h"
#include <chrono>
#include <string>
#include <utility>

struct SphereTestSummary {
    std::string gpuModel;
    int detailLevel = 0;
    int stressLevel = 0;
    long long durationMs = 0;
    double minFps = 0.0;
    double maxFps = 0.0;
    double avgFps = 0.0;
    double minClockGHz = 0.0;
    double maxClockGHz = 0.0;
    double avgClockGHz = 0.0;
    bool valid = false;
};

class SphereMetricTest : public BenchmarkTest {
public:
    SphereMetricTest(std::string testName,
                     long long durationMs,
                     double minVal,
                     double maxVal,
                     double avgVal)
        : BenchmarkTest(std::chrono::milliseconds{durationMs},
                        std::chrono::milliseconds{250}),
          m_name(std::move(testName))
    {
        set_summary(minVal, maxVal, avgVal);
    }

    std::string name() const override { return m_name; }

private:
    std::string m_name;
};
