#include "processing.hpp"

#include <stdexcept>
#include <utility>

namespace
{
    Dimensions ProductDimensions(const MatrixPair &matrices);

    constexpr AlgorithmList algorithms{{
        {"Классический", MultiplyClassic, false},
        {"Винограда", MultiplyWinograd, true},
        {"Винограда с +=", MultiplyWinogradCompound, true},
        {"Винограда со сдвигом", MultiplyWinogradShift, true}
    }};
}

const AlgorithmList &GetAlgorithms()
{
    return algorithms;
}

void CheckCompatibility(const Dimensions left, const Dimensions right)
{
    if (left.columns != right.rows)
    {
        throw std::invalid_argument(
            "Несовместимые размеры: число столбцов A должно совпадать с числом строк B.");
    }
}

Matrix MultiplyMatrices(const MatrixPair &matrices, const Algorithm &algorithm)
{
    PreparedProduct product(matrices, algorithm.usesSums);
    algorithm.multiply(product.data);
    return std::move(product.result);
}

PreparedProduct::PreparedProduct(const MatrixPair &matrices, const bool usesSums)
    : result(ProductDimensions(matrices)),
      rowSums(usesSums ? result.GetDimensions().rows : 0),
      columnSums(usesSums ? result.GetDimensions().columns : 0),
      data{matrices.left.GetRows(), matrices.right.GetRows(), result.GetRows(),
           rowSums.data(), columnSums.data(), result.GetDimensions().rows,
           matrices.left.GetDimensions().columns, result.GetDimensions().columns}
{
}

namespace
{
    Dimensions ProductDimensions(const MatrixPair &matrices)
    {
        const Dimensions left = matrices.left.GetDimensions();
        const Dimensions right = matrices.right.GetDimensions();
        CheckCompatibility(left, right);
        return {left.rows, right.columns};
    }
}
