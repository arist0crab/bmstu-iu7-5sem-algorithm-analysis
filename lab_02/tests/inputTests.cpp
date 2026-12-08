#include "input.hpp"
#include "matrixFixture.hpp"

#include <sstream>

namespace
{
    struct InvalidInput
    {
        std::string_view name;
        const char *text;
    };

    void CheckMenuOptions();
    void CheckDimensions();
    void CheckMatrixInput();
    void CheckRecoveryAfterInvalidOption();
    void CheckEmptyInput();
    void CheckInterruptedMatrixInput();
    void RejectMenuOption(const InvalidInput &example);
    void RejectDimensions(const InvalidInput &example);
    void RejectMatrixRow(const InvalidInput &example);
}

void RunInputTests(TestRunner &tests)
{
    const auto invalidOptions = {
        InvalidInput{"Пункт меню меньше нуля", "-1\n"},
        InvalidInput{"Пункт меню выше предела", "5\n"},
        InvalidInput{"Посторонние символы в пункте меню", "2x\n"},
        InvalidInput{"Лишний пункт меню в строке", "2 3\n"}
    };

    const auto invalidDimensions = {
        InvalidInput{"Нулевое число строк", "0 1\n"},
        InvalidInput{"Отрицательное число столбцов", "1 -1\n"},
        InvalidInput{"Число столбцов выше предела", "1 1001\n"},
        InvalidInput{"Пропущен второй размер", "2\n"},
        InvalidInput{"Лишнее значение в строке размеров", "1 2 3\n"},
        InvalidInput{"Размеры без разделителя", "1+2\n"}
    };

    const auto invalidRows = {
        InvalidInput{"В строке матрицы мало значений", "1\n"},
        InvalidInput{"В строке матрицы много значений", "1 2 3\n"},
        InvalidInput{"В строке матрицы дробное значение", "1 0.5\n"},
        InvalidInput{"Значение выше предела", "1 1000001\n"},
        InvalidInput{"Значение ниже предела", "-1000001 0\n"},
        InvalidInput{"Целое значение не представимо типом Value", "1 9223372036854775808\n"},
        InvalidInput{"Элементы строки без разделителя", "1-2\n"}
    };

    tests.Run("Чтение крайних пунктов меню", CheckMenuOptions);
    tests.Run("Чтение крайних размеров матрицы", CheckDimensions);
    tests.Run("Чтение прямоугольной матрицы", CheckMatrixInput);
    tests.Run("Чтение после ошибочной строки меню", CheckRecoveryAfterInvalidOption);
    tests.Run("Закрытие потока в меню", CheckEmptyInput);
    tests.Run("Закрытие потока посреди ввода матрицы", CheckInterruptedMatrixInput);

    for (const InvalidInput &example : invalidOptions)
        tests.Run(example.name, RejectMenuOption, example);

    for (const InvalidInput &example : invalidDimensions)
        tests.Run(example.name, RejectDimensions, example);

    for (const InvalidInput &example : invalidRows)
        tests.Run(example.name, RejectMatrixRow, example);
}

namespace
{
    void CheckMenuOptions()
    {
        std::istringstream input("  +4  \n0\n");
        Require(ReadMenuOption(input, 4) == 4, "Неверно прочитан последний пункт.");
        Require(ReadMenuOption(input, 4) == 0, "Неверно прочитан выход из меню.");
    }

    void CheckDimensions()
    {
        std::istringstream input("  +1\t1000  \n");
        const Dimensions dimensions = ReadDimensions(input);
        Require(dimensions.rows == 1 && dimensions.columns == MaxDimension,
                "Неверно прочитаны размеры.");
    }

    void CheckMatrixInput()
    {
        std::istringstream input("+1000000 0 -7\n-1000000\t5 2");
        const Matrix matrix = ReadMatrix(input, {2, 3});
        RequireMatrix(matrix, {{2, 3}, {MaxElement, 0, -7, -MaxElement, 5, 2}});
    }

    void CheckRecoveryAfterInvalidOption()
    {
        std::istringstream input("2 3\n4\n");
        const auto readOption = std::bind_front(ReadMenuOption, std::ref(input), 4U);

        RequireException<std::invalid_argument>(readOption);
        Require(readOption() == 4, "Следующий пункт меню недоступен после ошибочной строки.");
    }

    void CheckEmptyInput()
    {
        std::istringstream input;
        RequireException<EndOfInput>(std::bind_front(ReadMenuOption, std::ref(input), 4U));
    }

    void CheckInterruptedMatrixInput()
    {
        std::istringstream input("0 1\n");
        RequireException<EndOfInput>(std::bind_front(ReadMatrix, std::ref(input), Dimensions{2, 2}));
    }

    void RejectMenuOption(const InvalidInput &example)
    {
        std::istringstream input(example.text);
        RequireException<std::invalid_argument>(std::bind_front(ReadMenuOption, std::ref(input), 4U));
    }

    void RejectDimensions(const InvalidInput &example)
    {
        std::istringstream input(example.text);
        RequireException<std::invalid_argument>(std::bind_front(ReadDimensions, std::ref(input)));
    }

    void RejectMatrixRow(const InvalidInput &example)
    {
        std::istringstream input(example.text);
        RequireException<std::invalid_argument>(
            std::bind_front(ReadMatrix, std::ref(input), Dimensions{1, 2}));
    }
}
