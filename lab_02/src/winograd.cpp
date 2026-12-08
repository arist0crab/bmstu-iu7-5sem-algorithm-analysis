#include "multiplication.hpp"

namespace
{
    enum class Variant
    {
        Base,
        Compound,
        Shift
    };

    template<Variant variant>
    void CalculateProduct(const MultiplicationData &data);

    template<Variant variant>
    void CalculateRowSums(const MultiplicationData &data);

    template<Variant variant>
    void CalculateColumnSums(const MultiplicationData &data);

    template<Variant variant>
    void CalculatePairs(const MultiplicationData &data);

    template<Variant variant>
    void AddOddProducts(const MultiplicationData &data);
}

void MultiplyWinograd(const MultiplicationData &data)
{
    CalculateProduct<Variant::Base>(data);
}

void MultiplyWinogradCompound(const MultiplicationData &data)
{
    CalculateProduct<Variant::Compound>(data);
}

void MultiplyWinogradShift(const MultiplicationData &data)
{
    CalculateProduct<Variant::Shift>(data);
}

namespace
{
    template<Variant variant>
    void CalculateProduct(const MultiplicationData &data)
    {
        CalculateRowSums<variant>(data);
        CalculateColumnSums<variant>(data);
        CalculatePairs<variant>(data);

        if (data.inner % 2 == 1)
            AddOddProducts<variant>(data);
    }

    template<Variant variant>
    void CalculateRowSums(const MultiplicationData &data)
    {
        constexpr bool useShift = variant == Variant::Shift;
        const auto left = data.left;
        Value *const sums = data.rowSums;

        for (std::size_t row = 0; row < data.rows; ++row)
        {
            *(sums + row) = 0;

            for (std::size_t k = 0; k < data.inner / 2; ++k)
            {
                const Value product = *(*(left + row) + (useShift ? k << 1 : k * 2))
                    * *(*(left + row) + (useShift ? k << 1 : k * 2) + 1);

                if constexpr (variant == Variant::Compound)
                    *(sums + row) += product;
                else
                    *(sums + row) = *(sums + row) + product;
            }
        }
    }

    template<Variant variant>
    void CalculateColumnSums(const MultiplicationData &data)
    {
        constexpr bool useShift = variant == Variant::Shift;
        const auto right = data.right;
        Value *const sums = data.columnSums;

        for (std::size_t column = 0; column < data.columns; ++column)
        {
            *(sums + column) = 0;

            for (std::size_t k = 0; k < data.inner / 2; ++k)
            {
                const Value product = *(*(right + (useShift ? k << 1 : k * 2)) + column)
                    * *(*(right + (useShift ? k << 1 : k * 2) + 1) + column);

                if constexpr (variant == Variant::Compound)
                    *(sums + column) += product;
                else
                    *(sums + column) = *(sums + column) + product;
            }
        }
    }

    template<Variant variant>
    void CalculatePairs(const MultiplicationData &data)
    {
        constexpr bool useShift = variant == Variant::Shift;
        const auto left = data.left;
        const auto right = data.right;
        const auto result = data.result;
        const Value *const rowSums = data.rowSums;
        const Value *const columnSums = data.columnSums;

        for (std::size_t row = 0; row < data.rows; ++row)
        {
            for (std::size_t column = 0; column < data.columns; ++column)
            {
                *(*(result + row) + column) = -*(rowSums + row) - *(columnSums + column);

                for (std::size_t k = 0; k < data.inner / 2; ++k)
                {
                    const Value product =
                        (*(*(left + row) + (useShift ? k << 1 : k * 2))
                         + *(*(right + (useShift ? k << 1 : k * 2) + 1) + column))
                        * (*(*(left + row) + (useShift ? k << 1 : k * 2) + 1)
                           + *(*(right + (useShift ? k << 1 : k * 2)) + column));

                    if constexpr (variant == Variant::Compound)
                        *(*(result + row) + column) += product;
                    else
                        *(*(result + row) + column) = *(*(result + row) + column) + product;
                }
            }
        }
    }

    template<Variant variant>
    void AddOddProducts(const MultiplicationData &data)
    {
        const auto left = data.left;
        const auto right = data.right;
        const auto result = data.result;

        for (std::size_t row = 0; row < data.rows; ++row)
        {
            for (std::size_t column = 0; column < data.columns; ++column)
            {
                const Value product = *(*(left + row) + (data.inner - 1))
                    * *(*(right + (data.inner - 1)) + column);

                if constexpr (variant == Variant::Compound)
                    *(*(result + row) + column) += product;
                else
                    *(*(result + row) + column) = *(*(result + row) + column) + product;
            }
        }
    }
}
