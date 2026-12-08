#include "matrix.hpp"

#include <stdexcept>

namespace
{
    std::size_t ElementCount(const Dimensions dimensions);
}

Matrix::Matrix(const Dimensions dimensions)
    : dimensions(dimensions), elements(ElementCount(dimensions)), rows(dimensions.rows)
{
    for (std::size_t row = 0; row < dimensions.rows; ++row)
        *(rows.data() + row) = elements.data() + row * dimensions.columns;
}

Dimensions Matrix::GetDimensions() const
{
    return dimensions;
}

Value *const *Matrix::GetRows()
{
    return rows.data();
}

const Value *const *Matrix::GetRows() const
{
    return rows.data();
}

namespace
{
    std::size_t ElementCount(const Dimensions dimensions)
    {
        if (dimensions.rows == 0 || dimensions.rows > MaxDimension ||
            dimensions.columns == 0 || dimensions.columns > MaxDimension)
        {
            throw std::invalid_argument("Размеры матрицы должны быть от 1 до 1000.");
        }

        return dimensions.rows * dimensions.columns;
    }
}
