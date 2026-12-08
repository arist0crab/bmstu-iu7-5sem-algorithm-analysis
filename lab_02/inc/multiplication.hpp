#pragma once

#include "data.hpp"

struct MultiplicationData
{
    const Value *const *left;
    const Value *const *right;
    Value *const *result;
    Value *rowSums;
    Value *columnSums;
    std::size_t rows;
    std::size_t inner;
    std::size_t columns;
};

using MultiplyFunction = void (*)(const MultiplicationData &);

void MultiplyClassic(const MultiplicationData &data);
void MultiplyWinograd(const MultiplicationData &data);
void MultiplyWinogradCompound(const MultiplicationData &data);
void MultiplyWinogradShift(const MultiplicationData &data);
