/////////////////////////////////////////////////////////////////////////////////////////

// chapter : Debugging and Profiling Tools

/////////////////////////////////////////////////////////////////////////////////////////

// content : Microbenchmarking
//
// content : Library Google.Benchmark
//
// content : Statistical Stability
//
// content : Code Warm-Up
//
// content : Preventing Code Elimination
//
// content : Algorithm std::ranges::lower_bound
//
// content : Option -O3
//
// content : Frequency Scaling
//
// content : Address Space Layout Randomization (ASLR)
//
// content : Task Affinities
//
// content : Task Scheduling Algorithms
//
// content : Preemptive and Cooperative Multitasking
//
// content : First In First Out (FIFO) Algorithm
//
// content : Round Robin (RR) Algorithm
//
// content : Tools cpupower, uname, setarch, taskset, nproc and chrt

/////////////////////////////////////////////////////////////////////////////////////////

// support : sudo cpupower frequency-set --governor performance --min 5.0GHz --max 5.0GHz
//
// support : sudo setarch $(uname --machine) --addr-no-randomize ./07.23
//
// support : sudo taskset --cpu-list $(($(nproc) - 1)) ./07.23
//
// support : sudo chrt --fifo 99 ./07.23

/////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <vector>

/////////////////////////////////////////////////////////////////////////////////////////

#include <benchmark/benchmark.h>

/////////////////////////////////////////////////////////////////////////////////////////

void test_v1(benchmark::State & state)
{
    for (auto element : state)
    {
        auto x = 0.0;

        for (auto i = 0uz; i < 1 << 10; ++i)
        {
            x += std::pow(std::sin(x), 2) + std::pow(std::cos(x), 2);
        }

        benchmark::DoNotOptimize(x);
    }
}

/////////////////////////////////////////////////////////////////////////////////////////

void test_v2(benchmark::State & state)
{
    for (auto element : state)
    {
        auto x = 0.0;

        try
        {
            for (auto i = 0uz; true; ++i)
            {
                x += std::pow(std::sin(x), 2) + std::pow(std::cos(x), 2);

                if (i >= 1 << 10)
                {
                    throw std::runtime_error("error");
                }
            }
        }
        catch (...) {}

        benchmark::DoNotOptimize(x);
    }
}

/////////////////////////////////////////////////////////////////////////////////////////

void test_v3(benchmark::State & state)
{
    auto argument = state.range(0);

    for (auto element : state)
    {
        std::vector < int > vector(argument, 0);

        benchmark::DoNotOptimize(vector);
    }
}

/////////////////////////////////////////////////////////////////////////////////////////

void test_v4(benchmark::State & state)
{
    auto argument = state.range(0);

    std::vector < int > vector(argument, 0);

    std::ranges::iota(vector, 1);

    for (auto element : state)
    {
        auto iterator = std::ranges::lower_bound(vector, 0);

        benchmark::DoNotOptimize(iterator);
    }

    state.SetComplexityN(argument);
}

/////////////////////////////////////////////////////////////////////////////////////////

void test_v5(benchmark::State & state)
{
    for (auto element : state)
    {
        state.SkipWithError("error");

        break;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////

BENCHMARK(test_v1);

BENCHMARK(test_v2);

/////////////////////////////////////////////////////////////////////////////////////////

BENCHMARK(test_v3)->Arg(1);

/////////////////////////////////////////////////////////////////////////////////////////

BENCHMARK(test_v3)->DenseRange(1 << 10, 4 << 10, 1 << 10);

/////////////////////////////////////////////////////////////////////////////////////////

BENCHMARK(test_v3)->RangeMultiplier(2)->Range(1 << 10, 8 << 10);

/////////////////////////////////////////////////////////////////////////////////////////

BENCHMARK(test_v4)->RangeMultiplier(2)->Range(1 << 10, 1 << 20)->Complexity();

/////////////////////////////////////////////////////////////////////////////////////////

BENCHMARK(test_v5);

/////////////////////////////////////////////////////////////////////////////////////////

int main()
{
    benchmark::RunSpecifiedBenchmarks();
}

/////////////////////////////////////////////////////////////////////////////////////////