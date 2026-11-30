#include "benchmark.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>
Benchmark::Benchmark(std::chrono::milliseconds time,
                     std::chrono::milliseconds timeInterval)
    : m_time{time}, m_timeInterval{timeInterval}
{
}

void Benchmark::run()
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
double Benchmark::get_min() const { return m_minValue; }
double Benchmark::get_max() const { return m_maxValue; }
double Benchmark::get_avg() const { return m_avgValue; }
bool Benchmark::get_performed() const { return m_performed; }
std::chrono::milliseconds Benchmark::get_time() const { return m_time; }
std::chrono::milliseconds Benchmark::get_timeInterval() const
{
    return m_timeInterval;
}

void Benchmark::add_result(double result) { m_results.push_back(result); }

void Benchmark::set_min()
{
    m_minValue = *std::min_element(m_results.begin(), m_results.end());
}
void Benchmark::set_max()
{
    m_maxValue = *std::max_element(m_results.begin(), m_results.end());
}
void Benchmark::set_avg()
{
    const double total =
        std::accumulate(m_results.begin(), m_results.end(), 0.0);
    m_avgValue = total / m_results.size();
}