#pragma once
#include <chrono>
#include <string>
#include <vector>
class Benchmark
{
  public:
    virtual ~Benchmark() = default;
    Benchmark(std::chrono::milliseconds time, std::chrono::milliseconds timeInterval);
    virtual std::string name() const = 0;
    void run();

    const std::vector<double> &get_results() const;
    double get_min() const;
    double get_max() const;
    double get_avg() const;
    bool get_performed() const;
    std::chrono::milliseconds get_time() const;
    std::chrono::milliseconds get_timeInterval() const;

  protected:
    void add_result(double result);
    virtual void run_test() = 0;

  private:
    void set_min();
    void set_max();
    void set_avg();
    std::chrono::milliseconds m_time;
    std::chrono::milliseconds m_timeInterval;
    std::vector<double> m_results;
    double m_minValue{};
    double m_maxValue{};
    double m_avgValue{};
    bool m_performed{false};
};