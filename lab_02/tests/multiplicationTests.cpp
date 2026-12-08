#include "matrixFixture.hpp"
#include "processing.hpp"

namespace
{
    struct ProductCase
    {
        std::string_view name;
        MatrixFixture left;
        MatrixFixture right;
        MatrixFixture expected;
    };

    struct ProductTest
    {
        const ProductCase &example;
        const Algorithm &algorithm;
    };

    void CheckAlgorithms();
    void CheckProduct(const ProductTest &test);
    void CheckIncompatibleDimensions(const Algorithm &algorithm);
    void CheckLargestInnerDimension(const Algorithm &algorithm);
    void CheckReusedBuffers(const Algorithm &algorithm);
    void CheckInvalidMatrixDimensions(const Dimensions &dimensions);
}

void RunMultiplicationTests(TestRunner &tests)
{
    const auto examples = {
        ProductCase{"одна пара", {{1, 2}, {2, -3}}, {{2, 1}, {4, 5}}, {{1, 1}, {-7}}},
        ProductCase{"без полных пар", {{2, 1}, {2, -1}}, {{1, 2}, {3, 0}}, {{2, 2}, {6, 0, -3, 0}}},
        ProductCase{"нечётная внутренняя размерность", {{2, 3}, {1, 2, 3, 0, -1, 2}},
                    {{3, 2}, {2, 0, 1, 3, -1, 4}}, {{2, 2}, {1, 18, -3, 5}}},
        ProductCase{"нулевой столбец", {{1, 2}, {3, 4}}, {{2, 1}, {0, 0}}, {{1, 1}, {0}}},
        ProductCase{"крайние значения элементов", {{1, 1}, {MaxElement}}, {{1, 1}, {-MaxElement}},
                    {{1, 1}, {-1'000'000'000'000}}},
        ProductCase{"несколько пар, прямоугольный результат", {{2, 4}, {1, 2, 3, 4, -1, 0, 5, 2}},
                    {{4, 3}, {1, 0, -2, 2, -1, 3, 0, 4, 1, -3, 2, 0}},
                    {{2, 3}, {-7, 18, 7, -7, 24, 7}}}
    };

    tests.Run("Список алгоритмов", CheckAlgorithms);
    tests.Run("Размер матрицы равен нулю", CheckInvalidMatrixDimensions, {0, 1});
    tests.Run("Размер матрицы выше предела", CheckInvalidMatrixDimensions, {1, MaxDimension + 1});

    for (const Algorithm &algorithm : GetAlgorithms())
    {
        const std::string prefix = std::string(algorithm.name) + ". ";

        for (const ProductCase &example : examples)
        {
            tests.Run(prefix + std::string(example.name), CheckProduct, {example, algorithm});
        }

        tests.Run(prefix + "несовместимые размеры", CheckIncompatibleDimensions, algorithm);
        tests.Run(prefix + "максимальная внутренняя размерность", CheckLargestInnerDimension, algorithm);
        tests.Run(prefix + "повторное использование буферов", CheckReusedBuffers, algorithm);
    }
}

namespace
{
    void CheckAlgorithms()
    {
        const auto expected = {MultiplyClassic, MultiplyWinograd, MultiplyWinogradCompound,
                               MultiplyWinogradShift};
        const AlgorithmList &algorithms = GetAlgorithms();
        Require(algorithms.size() == expected.size(), "Неверное число алгоритмов.");
        const MultiplyFunction *function = expected.begin();

        for (const Algorithm &algorithm : algorithms)
        {
            Require(algorithm.multiply == *function, "В меню зарегистрирована другая функция.");
            Require(algorithm.usesSums == (*function != MultiplyClassic),
                    "Неверная настройка рабочих буферов.");
            ++function;
        }
    }

    void CheckProduct(const ProductTest &test)
    {
        const Matrix left = MakeMatrix(test.example.left);
        const Matrix right = MakeMatrix(test.example.right);
        const Matrix result = MultiplyMatrices({left, right}, test.algorithm);

        RequireMatrix(result, test.example.expected);
        RequireMatrix(left, test.example.left);
        RequireMatrix(right, test.example.right);
    }

    void CheckIncompatibleDimensions(const Algorithm &algorithm)
    {
        const Matrix left({1, 2});
        const Matrix right({1, 2});
        bool rejected = false;

        try
        {
            const Matrix result = MultiplyMatrices({left, right}, algorithm);
        }
        catch (const std::invalid_argument &error)
        {
            rejected = true;
            Require(std::string_view(error.what()).starts_with("Несовместимые размеры"),
                    "Сообщение не указывает причину ошибки.");
        }

        Require(rejected, "Умножение вернуло результат для несовместимых размеров.");
    }

    void CheckLargestInnerDimension(const Algorithm &algorithm)
    {
        Matrix left({1, MaxDimension});
        Matrix right({MaxDimension, 1});
        std::fill_n(*left.GetRows(), MaxDimension, MaxElement);

        const auto rows = right.GetRows();

        for (std::size_t row = 0; row < MaxDimension; ++row)
            **(rows + row) = -MaxElement;

        const Matrix result = MultiplyMatrices({left, right}, algorithm);
        RequireMatrix(result, {{1, 1}, {-1'000'000'000'000'000}});
    }

    void CheckReusedBuffers(const Algorithm &algorithm)
    {
        const Matrix left = MakeMatrix({{1, 3}, {1, 2, 3}});
        const Matrix right = MakeMatrix({{3, 1}, {2, 1, -1}});
        PreparedProduct product({left, right}, algorithm.usesSums);

        **product.result.GetRows() = -100;
        std::fill(product.rowSums.begin(), product.rowSums.end(), 100);
        std::fill(product.columnSums.begin(), product.columnSums.end(), 100);

        for (std::size_t call = 0; call < 2; ++call)
        {
            algorithm.multiply(product.data);
            RequireMatrix(product.result, {{1, 1}, {1}});
        }
    }

    void CheckInvalidMatrixDimensions(const Dimensions &dimensions)
    {
        bool rejected = false;

        try
        {
            const Matrix matrix(dimensions);
        }
        catch (const std::invalid_argument &)
        {
            rejected = true;
        }

        Require(rejected, "Конструктор принял недопустимые размеры.");
    }
}
