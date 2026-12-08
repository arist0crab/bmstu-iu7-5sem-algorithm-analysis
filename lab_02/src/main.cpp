#include <cstdlib>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string_view>

#include "benchmark.hpp"
#include "input.hpp"
#include "output.hpp"

namespace
{
    void RunInteractive();
    void ReadAndMultiply(const Algorithm &algorithm);
    void RunBenchmark();
}

int main(const int argc, char **const argv)
{
    int status = EXIT_SUCCESS;

    try
    {
        if (argc == 1)
            RunInteractive();
        else if (argc == 2 && std::string_view(*(argv + 1)) == "--benchmark")
            RunBenchmark();
        else
            throw std::invalid_argument("Использование: app.exe с опцией --benchmark или без аргументов.");
    }
    catch (const EndOfInput &)
    {
        
    }
    catch (const std::bad_alloc &)
    {
        PrintError("Недостаточно памяти.");
        status = EXIT_FAILURE;
    }
    catch (const std::exception &error)
    {
        PrintError(error.what());
        status = EXIT_FAILURE;
    }

    return status;
}

namespace
{
    void RunInteractive()
    {
        const AlgorithmList &algorithms = GetAlgorithms();
        bool isRunning = true;

        while (isRunning)
        {
            PrintMenu(algorithms);

            try
            {
                const std::size_t option = ReadMenuOption(std::cin, algorithms.size());
                isRunning = option != 0;

                if (isRunning)
                    ReadAndMultiply(*(algorithms.data() + (option - 1)));
            }
            catch (const std::invalid_argument &error)
            {
                PrintError(error.what());
            }
        }
    }

    void ReadAndMultiply(const Algorithm &algorithm) try
    {
        PrintPrompt("Введите число строк и столбцов матрицы A: ");
        const Dimensions leftDimensions = ReadDimensions(std::cin);

        PrintPrompt("Введите число строк и столбцов матрицы B: ");
        const Dimensions rightDimensions = ReadDimensions(std::cin);
        CheckCompatibility(leftDimensions, rightDimensions);

        PrintPrompt("Введите элементы матрицы A построчно:\n");
        const Matrix left = ReadMatrix(std::cin, leftDimensions);

        PrintPrompt("Введите элементы матрицы B построчно:\n");
        const Matrix right = ReadMatrix(std::cin, rightDimensions);

        const Matrix result = MultiplyMatrices({left, right}, algorithm);
        PrintMatrix(result);
    }
    catch (const EndOfInput &)
    {
        throw std::runtime_error("Ввод матриц завершился до получения всех данных.");
    }

    void RunBenchmark()
    {
        PrintBenchmarkHeader();

        for (std::size_t parity = 0; parity < 2; ++parity)
            for (std::size_t order = 10 + parity; order <= 200 + parity; order += 10)
                PrintBenchmarkResult(MeasureOrder(order));
    }
}
