#pragma once

#include <array>
#include <string_view>

#include "matrix.hpp"
#include "multiplication.hpp"

inline constexpr std::size_t AlgorithmCount = 4;

struct Algorithm
{
    std::string_view name;
    MultiplyFunction multiply;
    bool usesSums;
};

using AlgorithmList = std::array<Algorithm, AlgorithmCount>;

struct PreparedProduct
{
    PreparedProduct(const MatrixPair &matrices, const bool usesSums);

    PreparedProduct(const PreparedProduct &) = delete;
    PreparedProduct &operator=(const PreparedProduct &) = delete;

    Matrix result;
    std::vector<Value> rowSums;
    std::vector<Value> columnSums;
    const MultiplicationData data;
};

const AlgorithmList &GetAlgorithms();
void CheckCompatibility(const Dimensions left, const Dimensions right);
Matrix MultiplyMatrices(const MatrixPair &matrices, const Algorithm &algorithm);
