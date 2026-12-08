#include "input.hpp"

#include <charconv>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    std::string ReadLine(std::istream &input);
    bool ReadInteger(std::istringstream &line, Value &value);
    bool HasTrailingInput(std::istringstream &line);
    void ReadRow(std::istringstream &line, Value *const row, const std::size_t columns);
}

std::size_t ReadMenuOption(std::istream &input, const std::size_t maxOption)
{
    std::istringstream line(ReadLine(input));
    Value option = 0;

    if (!ReadInteger(line, option) || HasTrailingInput(line) || option < 0 ||
        static_cast<std::uint64_t>(option) > maxOption)
    {
        throw std::invalid_argument("Введите номер пункта меню.");
    }

    return static_cast<std::size_t>(option);
}

Dimensions ReadDimensions(std::istream &input)
{
    std::istringstream line(ReadLine(input));
    Value rows = 0;
    Value columns = 0;
    constexpr Value limit = static_cast<Value>(MaxDimension);

    if (!ReadInteger(line, rows) || !ReadInteger(line, columns) || HasTrailingInput(line) ||
        rows < 1 || rows > limit || columns < 1 || columns > limit)
    {
        throw std::invalid_argument("Введите два целых размера от 1 до 1000.");
    }

    return {static_cast<std::size_t>(rows), static_cast<std::size_t>(columns)};
}

Matrix ReadMatrix(std::istream &input, const Dimensions dimensions)
{
    Matrix matrix(dimensions);
    const auto rows = matrix.GetRows();

    for (std::size_t row = 0; row < dimensions.rows; ++row)
    {
        std::istringstream line(ReadLine(input));
        ReadRow(line, *(rows + row), dimensions.columns);
    }

    return matrix;
}

namespace
{
    std::string ReadLine(std::istream &input)
    {
        std::string line;

        if (!std::getline(input, line))
        {
            if (input.eof() && !input.bad())
                throw EndOfInput{};

            throw std::runtime_error("Не удалось прочитать входные данные.");
        }

        return line;
    }

    bool HasTrailingInput(std::istringstream &line)
    {
        line >> std::ws;
        return !line.eof();
    }

    bool ReadInteger(std::istringstream &line, Value &value)
    {
        std::string token;

        if (!(line >> token))
            return false;

        const char *first = token.data();
        const char *const last = first + token.size();

        if (*first == '+')
        {
            ++first;

            if (first == last || *first < '0' || *first > '9')
                return false;
        }

        const auto parsed = std::from_chars(first, last, value);
        return parsed.ec == std::errc{} && parsed.ptr == last;
    }

    void ReadRow(std::istringstream &line, Value *const row, const std::size_t columns)
    {
        for (std::size_t column = 0; column < columns; ++column)
        {
            Value value = 0;

            if (!ReadInteger(line, value) || value < -MaxElement || value > MaxElement)
            {
                throw std::invalid_argument(
                    "В строке матрицы должно быть указанное число целых элементов от −1000000 до 1000000.");
            }

            *(row + column) = value;
        }

        if (HasTrailingInput(line))
            throw std::invalid_argument("В строке матрицы больше элементов, чем столбцов.");
    }
}
