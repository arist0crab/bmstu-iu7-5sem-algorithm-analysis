#pragma once

#include <cstdint>

#include "processing.hpp"

inline constexpr std::uint32_t BenchmarkSeed = 42;
inline constexpr std::size_t BenchmarkSeriesCount = 9;

struct BenchmarkRow
{
    std::string_view algorithm;
    double medianMicroseconds;
    double iqrMicroseconds;
    double baseRatio;
    double meanMilliseconds;
};

struct BenchmarkResult
{
    std::size_t order;
    std::size_t calls;
    std::array<BenchmarkRow, AlgorithmCount> rows;
};

BenchmarkResult MeasureOrder(const std::size_t order);
