#pragma once
#include "benchmark.h"
#include "gpu.h"

#include <vector>
class Test{
    public:
        enum class BenchmarkName{
            benchmark,
            type1,
            type2,
            type3,
        };
        explicit Test(const Gpu& testedGpu /*, test parameters list*/);
        void run_test(BenchmarkName type);
        std::string get_name(BenchmarkName type);
        double get_min(BenchmarkName type);
        double get_max(BenchmarkName type);
        double get_avg(BenchmarkName type);
        long long get_time(BenchmarkName type);
        bool get_tested();
    private:
        Gpu m_testedGpu;
        bool tested {false};
        Benchmark& get_benchmark(BenchmarkName type);
        std::vector<std::unique_ptr<Benchmark>> benchmarks;
};