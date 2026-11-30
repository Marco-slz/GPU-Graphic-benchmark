
#include "test.h"
Test::Test(const Gpu& testedGpu /*, test parameters list*/)
    : m_testedGpu{testedGpu}
{
}
Benchmark &Test::get_benchmark(BenchmarkName type)
{
    switch (type)
    {
    case BenchmarkName::type1:
        return *benchmarks[0];

    case BenchmarkName::type2:
        return *benchmarks[1];

    case BenchmarkName::type3:
        return *benchmarks[2];
    }

    throw std::invalid_argument("Unknown benchmark type");
}

void Test::run_test(BenchmarkName type){}

std::string Test::get_name(BenchmarkName type){
    return "default";
}
double Test::get_min(BenchmarkName type){
    return 0.0;
}
double Test::get_max(BenchmarkName type){
    return 0.0;
}
double Test::get_avg(BenchmarkName type){
    return 0.0;
}
long long Test::get_time(BenchmarkName type){
 return 0;
}
bool Test::get_tested(){
 return true;
}
