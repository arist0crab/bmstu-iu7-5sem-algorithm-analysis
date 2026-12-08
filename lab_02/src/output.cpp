#include "output.hpp"

#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <stdexcept>
#include <string>
#include <system_error>

namespace
{
    void SaveBenchmarkCsv(const std::filesystem::path &path,
                          const std::span<const BenchmarkResult> results);
}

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

void WriteBenchmarkCsv(std::ostream &output, const std::span<const BenchmarkResult> results)
{
    output.imbue(std::locale::classic());
    output << "order,algorithm,calls,mean_ms\n" << std::fixed << std::setprecision(9);

    for (const BenchmarkResult &result : results)
        for (const BenchmarkRow &row : result.rows)
            output << result.order << ',' << row.algorithm << ',' << result.calls << ','
                   << row.meanMilliseconds << '\n';
}

std::filesystem::path SaveBenchmarkTables(const std::span<const BenchmarkResult> even,
                                          const std::span<const BenchmarkResult> odd)
{
    std::string directory = "benchmark-results-XXXXXX";

    if (mkdtemp(directory.data()) == nullptr)
        throw std::system_error(errno, std::generic_category(), "Не удалось создать каталог для CSV");

    const std::filesystem::path destination(directory);
    const auto evenPath = destination / "even.csv";
    const auto oddPath = destination / "odd.csv";

    try
    {
        SaveBenchmarkCsv(evenPath, even);
        SaveBenchmarkCsv(oddPath, odd);
    }
    catch (...)
    {
        std::error_code cleanupError;
        std::filesystem::remove(evenPath, cleanupError);
        std::filesystem::remove(oddPath, cleanupError);
        std::filesystem::remove(destination, cleanupError);
        throw;
    }

    return destination;
}

void PrintBenchmarkLocation(const std::filesystem::path &directory)
{
    std::cerr << "Таблицы замеров сохранены в " << directory << '\n';
}

namespace
{
    void SaveBenchmarkCsv(const std::filesystem::path &path,
                          const std::span<const BenchmarkResult> results)
    {
        std::ofstream output(path);

        if (!output)
            throw std::runtime_error("Не удалось открыть файл " + path.string() + " для записи.");

        WriteBenchmarkCsv(output, results);
        output.close();

        if (!output)
            throw std::runtime_error("Не удалось записать файл " + path.string() + ".");
    }
}
