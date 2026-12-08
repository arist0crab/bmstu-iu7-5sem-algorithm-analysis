#pragma once

#include <istream>

#include "matrix.hpp"

struct EndOfInput
{
};

std::size_t ReadMenuOption(std::istream &input, const std::size_t maxOption);
Dimensions ReadDimensions(std::istream &input);
Matrix ReadMatrix(std::istream &input, const Dimensions dimensions);
