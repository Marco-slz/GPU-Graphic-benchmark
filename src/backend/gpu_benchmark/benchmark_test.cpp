#include "benchmark_test.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>
BenchmarkTest::BenchmarkTest(std::chrono::milliseconds time,
                     std::chrono::milliseconds timeInterval)
    : m_time{time}, m_timeInterval{timeInterval}
{
}

void BenchmarkTest::run()
{
    if (m_performed)
        throw std::runtime_error("Test already performed.");
    run_test();
    if(m_results.empty()) throw std::runtime_error("No results produced.");
    set_min();
    set_max();
    set_avg();
    m_performed = true;
}
double BenchmarkTest::get_min() const { return m_minValue; }
double BenchmarkTest::get_max() const { return m_maxValue; }
double BenchmarkTest::get_avg() const { return m_avgValue; }
bool BenchmarkTest::get_performed() const { return m_performed; }
std::chrono::milliseconds BenchmarkTest::get_time() const { return m_time; }
std::chrono::milliseconds BenchmarkTest::get_timeInterval() const
{
    return m_timeInterval;
}

void BenchmarkTest::add_result(double result) { m_results.push_back(result); }

void BenchmarkTest::set_summary(double minVal, double maxVal, double avgVal)
{
    m_minValue = minVal;
    m_maxValue = maxVal;
    m_avgValue = avgVal;
    m_performed = true;
}

void BenchmarkTest::set_min()
{
    m_minValue = *std::min_element(m_results.begin(), m_results.end());
}
void BenchmarkTest::set_max()
{
    m_maxValue = *std::max_element(m_results.begin(), m_results.end());
}
void BenchmarkTest::set_avg()
{
    const double total =
        std::accumulate(m_results.begin(), m_results.end(), 0.0);
    m_avgValue = total / m_results.size();
}