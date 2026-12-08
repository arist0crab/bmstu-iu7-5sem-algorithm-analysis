#include "matrixFixture.hpp"
#include "output.hpp"

#include <iostream>
#include <sstream>

namespace
{
    class StreamCapture
    {
    public:
        explicit StreamCapture(std::ostream &stream);
        ~StreamCapture();

        StreamCapture(const StreamCapture &) = delete;
        StreamCapture &operator=(const StreamCapture &) = delete;

        std::string Text() const;

    private:
        std::ostringstream buffer;
        std::ostream &stream;
        std::streambuf *const original;
        const std::ios::fmtflags flags;
        const std::streamsize precision;
    };

    void CheckMatrixOutput();
    void CheckErrorOutput();
    void CheckBenchmarkOutput();
}

void RunOutputTests(TestRunner &tests)
{
    tests.Run("Вывод прямоугольной матрицы", CheckMatrixOutput);
    tests.Run("Вывод сообщения об ошибке", CheckErrorOutput);
    tests.Run("Вывод готовых замеров в CSV", CheckBenchmarkOutput);
}

namespace
{
    void CheckMatrixOutput()
    {
        const Matrix matrix = MakeMatrix({{2, 3}, {0, 1, -2, 3, 0, 4}});
        const StreamCapture capture(std::cout);

        PrintMatrix(matrix);
        Require(capture.Text() == "Результат (2 x 3):\n0 1 -2\n3 0 4\n", "Вывод матрицы отличается от эталона.");
    }

    void CheckErrorOutput()
    {
        const StreamCapture capture(std::cerr);

        PrintError("Несовместимые размеры.");
        Require(capture.Text() == "Ошибка: Несовместимые размеры.\n", "Текст ошибки отличается от эталона.");
    }

    void CheckBenchmarkOutput()
    {
        const BenchmarkResult result{10, 8, {{
            {"A", 2.0, 0.0, 1.5},
            {"B", 3.0, 0.5, 1.0},
            {"C", 1.5, 0.25, 2.0},
            {"D", 1.0, 0.125, 3.0}
        }}};
        const StreamCapture capture(std::cout);

        PrintBenchmarkHeader();
        PrintBenchmarkResult(result);
        Require(capture.Text() == "order,calls,algorithm,median_us,iqr_us,base_ratio\n"
                                 "10,8,A,2.000000,0.000000,1.500000\n"
                                 "10,8,B,3.000000,0.500000,1.000000\n"
                                 "10,8,C,1.500000,0.250000,2.000000\n"
                                 "10,8,D,1.000000,0.125000,3.000000\n",
                "Таблица замеров отличается от эталона.");
    }

    StreamCapture::StreamCapture(std::ostream &stream)
        : stream(stream), original(stream.rdbuf(buffer.rdbuf())), flags(stream.flags()),
          precision(stream.precision())
    {
    }

    StreamCapture::~StreamCapture()
    {
        stream.rdbuf(original);
        stream.flags(flags);
        stream.precision(precision);
    }

    std::string StreamCapture::Text() const
    {
        return buffer.str();
    }
}
