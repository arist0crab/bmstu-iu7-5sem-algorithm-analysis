#pragma once

#include <cstddef>
#include <cstdint>

using Value = std::int64_t;

inline constexpr std::size_t MaxDimension = 1000;
inline constexpr Value MaxElement = 1'000'000;

struct Dimensions
{
    std::size_t rows;
    std::size_t columns;
};
