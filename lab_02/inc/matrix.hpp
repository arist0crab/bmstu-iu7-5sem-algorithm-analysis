#pragma once

#include <vector>

#include "data.hpp"

class Matrix
{
public:
    explicit Matrix(const Dimensions dimensions);

    Matrix(const Matrix &) = delete;
    Matrix &operator=(const Matrix &) = delete;
    Matrix(Matrix &&) noexcept = default;
    Matrix &operator=(Matrix &&) = delete;

    Dimensions GetDimensions() const;
    Value *const *GetRows();
    const Value *const *GetRows() const;

private:
    Dimensions dimensions;
    std::vector<Value> elements;
    std::vector<Value *> rows;
};

struct MatrixPair
{
    const Matrix &left;
    const Matrix &right;
};
