#pragma once

#include <algorithm>
#include <initializer_list>

#include "matrix.hpp"
#include "testRunner.hpp"

struct MatrixFixture
{
    Dimensions dimensions;
    std::initializer_list<Value> values;
};

inline Matrix MakeMatrix(const MatrixFixture &fixture)
{
    const Dimensions dimensions = fixture.dimensions;
    Require(fixture.values.size() == dimensions.rows * dimensions.columns,
            "Неверное количество элементов в тестовых данных.");

    Matrix matrix(dimensions);
    const auto rows = matrix.GetRows();
    const Value *values = fixture.values.begin();

    for (std::size_t row = 0; row < dimensions.rows; ++row)
    {
        std::copy_n(values, dimensions.columns, *(rows + row));
        values += dimensions.columns;
    }

    return matrix;
}

inline void RequireMatrix(const Matrix &actual, const MatrixFixture &expected)
{
    const Dimensions dimensions = actual.GetDimensions();
    Require(dimensions.rows == expected.dimensions.rows, "Неверное число строк.");
    Require(dimensions.columns == expected.dimensions.columns, "Неверное число столбцов.");
    Require(expected.values.size() == dimensions.rows * dimensions.columns,
            "Неверное количество элементов в эталоне.");

    const auto rows = actual.GetRows();
    const Value *expectedValue = expected.values.begin();

    for (std::size_t row = 0; row < dimensions.rows; ++row)
    {
        for (std::size_t column = 0; column < dimensions.columns; ++column)
        {
            const Value actualValue = *(*(rows + row) + column);

            if (actualValue != *expectedValue)
            {
                throw std::runtime_error("Строка " + std::to_string(row + 1)
                    + ", столбец " + std::to_string(column + 1) + ". Ожидалось "
                    + std::to_string(*expectedValue) + ", получено " + std::to_string(actualValue) + ".");
            }

            ++expectedValue;
        }
    }
}
