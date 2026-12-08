#include "output.hpp"

#include <iomanip>
#include <iostream>

void PrintMenu(const AlgorithmList &algorithms)
{
    std::cout << "\nУмножение матриц\n0. Выход\n";
    std::size_t number = 1;

    for (const Algorithm &algorithm : algorithms)
    {
        std::cout << number << ". " << algorithm.name << '\n';
        ++number;
    }

    PrintPrompt("Выберите алгоритм: ");
}

void PrintPrompt(const std::string_view prompt)
{
    std::cout << prompt << std::flush;
}

void PrintMatrix(const Matrix &matrix)
{
    const Dimensions dimensions = matrix.GetDimensions();
    const auto rows = matrix.GetRows();

    std::cout << "Результат (" << dimensions.rows << " x " << dimensions.columns << "):\n";

    for (std::size_t row = 0; row < dimensions.rows; ++row)
    {
        const Value *const values = *(rows + row);
        std::cout << *values;

        for (std::size_t column = 1; column < dimensions.columns; ++column)
            std::cout << ' ' << *(values + column);

        std::cout << '\n';
    }
}

void PrintError(const std::string_view error)
{
    std::cerr << "Ошибка: " << error << '\n';
}

void PrintBenchmarkHeader()
{
    std::cout << "order,calls,algorithm,median_us,iqr_us,base_ratio\n" << std::flush;
}

void PrintBenchmarkResult(const BenchmarkResult &result)
{
    std::cout << std::fixed << std::setprecision(6);

    for (const BenchmarkRow &row : result.rows)
    {
        std::cout << result.order << ',' << result.calls << ',' << row.algorithm << ','
                  << row.medianMicroseconds << ',' << row.iqrMicroseconds << ','
                  << row.baseRatio << '\n';
    }

    std::cout << std::flush;
}
