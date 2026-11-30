#pragma once
#include <chrono>
#include <string>
#include <vector>
class BenchmarkTest
{
  public:
    BenchmarkTest(std::chrono::milliseconds time, std::chrono::milliseconds timeInterval);
    virtual std::string name() const {return "test";};
    void run();

    // const std::vector<double> &get_results() const;
    double get_min() const;
    double get_max() const;
    double get_avg() const;
    bool get_performed() const;
    std::chrono::milliseconds get_time() const;
    std::chrono::milliseconds get_timeInterval() const;

  protected:
    void add_result(double result);
    void set_summary(double minVal, double maxVal, double avgVal);
    virtual void run_test() {};

  private:
    void set_min();
    void set_max();
    void set_avg();
    std::chrono::milliseconds m_time{10};
    std::chrono::milliseconds m_timeInterval{10};
    std::vector<double> m_results;
    double m_minValue{10};
    double m_maxValue{10};
    double m_avgValue{10};
    bool m_performed{false};
};