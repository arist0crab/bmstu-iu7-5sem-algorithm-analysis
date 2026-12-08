#include "multiplication.hpp"

void MultiplyClassic(const MultiplicationData &data)
{
    const auto left = data.left;
    const auto right = data.right;
    const auto result = data.result;

    for (std::size_t row = 0; row < data.rows; ++row)
    {
        for (std::size_t column = 0; column < data.columns; ++column)
        {
            *(*(result + row) + column) = 0;

            for (std::size_t k = 0; k < data.inner; ++k)
            {
                *(*(result + row) + column) = *(*(result + row) + column)
                    + *(*(left + row) + k) * *(*(right + k) + column);
            }
        }
    }
}
