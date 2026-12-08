#include "benchmark.hpp"

#include <algorithm>
#include <cerrno>
#include <ctime>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <system_error>

namespace
{
    constexpr double MinSeriesSeconds = 0.1;
    constexpr double MicrosecondsPerMillisecond = 1'000.0;
    using Samples = std::array<double, BenchmarkSeriesCount>;
    using SampleTable = std::array<Samples, AlgorithmCount>;

    void FillRandom(Matrix &matrix, std::mt19937 &generator);
    bool EqualMatrices(const Matrix &left, const Matrix &right);
    void VerifyAndWarmUp(const MatrixPair &inputs, const PreparedProduct &product);
    timespec ProcessTime();
    double MeasureSeries(const Algorithm &algorithm, const MultiplicationData &data,
                         const std::size_t calls);
    std::size_t ChooseCallCount(const MultiplicationData &data);
    SampleTable CollectSamples(const MultiplicationData &data, const std::size_t calls);
    void SummarizeSamples(BenchmarkResult &result, SampleTable &samples);
    double Median(const double *const sorted, const std::size_t count);
}

BenchmarkResult MeasureOrder(const std::size_t order)
{
    Matrix left({order, order});
    Matrix right({order, order});
    std::mt19937 generator(BenchmarkSeed);
    FillRandom(left, generator);
    FillRandom(right, generator);

    const MatrixPair inputs{left, right};
    const PreparedProduct product(inputs, true);
    VerifyAndWarmUp(inputs, product);

    const std::size_t calls = ChooseCallCount(product.data);
    SampleTable samples = CollectSamples(product.data, calls);
    BenchmarkResult result{order, calls, {}};
    SummarizeSamples(result, samples);
    return result;
}

namespace
{
    void FillRandom(Matrix &matrix, std::mt19937 &generator)
    {
        std::uniform_int_distribution<Value> distribution(-10, 10);
        const Dimensions dimensions = matrix.GetDimensions();
        const auto rows = matrix.GetRows();

        for (std::size_t row = 0; row < dimensions.rows; ++row)
            for (std::size_t column = 0; column < dimensions.columns; ++column)
                *(*(rows + row) + column) = distribution(generator);
    }

    bool EqualMatrices(const Matrix &left, const Matrix &right)
    {
        const Dimensions dimensions = left.GetDimensions();
        const Dimensions other = right.GetDimensions();
        const auto leftRows = left.GetRows();
        const auto rightRows = right.GetRows();
        bool equal = dimensions.rows == other.rows && dimensions.columns == other.columns;

        for (std::size_t row = 0; row < dimensions.rows && equal; ++row)
        {
            const Value *const leftRow = *(leftRows + row);
            equal = std::equal(leftRow, leftRow + dimensions.columns, *(rightRows + row));
        }

        return equal;
    }

    void VerifyAndWarmUp(const MatrixPair &inputs, const PreparedProduct &product)
    {
        const AlgorithmList &algorithms = GetAlgorithms();
        const Matrix expected = MultiplyMatrices(inputs, algorithms.front());

        for (const Algorithm &algorithm : algorithms)
        {
            algorithm.multiply(product.data);

            if (!EqualMatrices(expected, product.result))
                throw std::logic_error("Результаты алгоритмов не совпадают.");
        }

        for (const Algorithm &algorithm : algorithms)
            algorithm.multiply(product.data);
    }

    timespec ProcessTime()
    {
        timespec now{};

        if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &now) != 0)
            throw std::system_error(errno, std::generic_category(), "Ошибка чтения процессорных часов");

        return now;
    }

    double MeasureSeries(const Algorithm &algorithm, const MultiplicationData &data,
                         const std::size_t calls)
    {
        const timespec start = ProcessTime();

        for (std::size_t call = 0; call < calls; ++call)
            algorithm.multiply(data);

        const timespec finish = ProcessTime();
        return static_cast<double>(finish.tv_sec - start.tv_sec)
            + static_cast<double>(finish.tv_nsec - start.tv_nsec) / 1'000'000'000.0;
    }

    std::size_t ChooseCallCount(const MultiplicationData &data)
    {
        const AlgorithmList &algorithms = GetAlgorithms();
        std::size_t calls = 1;

        for (const Algorithm &algorithm : algorithms)
        {
            bool needsMoreCalls = true;

            while (needsMoreCalls)
            {
                needsMoreCalls = MeasureSeries(algorithm, data, calls) < MinSeriesSeconds;

                if (needsMoreCalls)
                {
                    if (calls > std::numeric_limits<std::size_t>::max() / 2)
                        throw std::overflow_error("Слишком много вызовов для серии замеров.");

                    calls *= 2;
                }
            }
        }

        return calls;
    }

    SampleTable CollectSamples(const MultiplicationData &data, const std::size_t calls)
    {
        const Algorithm *const algorithms = GetAlgorithms().data();
        SampleTable samples{};

        for (std::size_t series = 0; series < BenchmarkSeriesCount; ++series)
        {
            for (std::size_t position = 0; position < AlgorithmCount; ++position)
            {
                const std::size_t index = (series + position) % AlgorithmCount;
                const double seconds = MeasureSeries(*(algorithms + index), data, calls);

                *((samples.data() + index)->data() + series) =
                    seconds * 1'000'000.0 / static_cast<double>(calls);
            }
        }

        return samples;
    }

    void SummarizeSamples(BenchmarkResult &result, SampleTable &samples)
    {
        const Algorithm *const algorithms = GetAlgorithms().data();

        for (std::size_t index = 0; index < AlgorithmCount; ++index)
        {
            Samples &series = *(samples.data() + index);
            const double totalMicroseconds = std::accumulate(series.begin(), series.end(), 0.0);
            const double meanMilliseconds = totalMicroseconds / static_cast<double>(series.size())
                / MicrosecondsPerMillisecond;

            std::sort(series.begin(), series.end());
            const double *const times = series.data();
            const std::size_t half = series.size() / 2;

            const double lowerQuartile = Median(times, half);
            const double upperQuartile = Median(times + (series.size() + 1) / 2, half);
            *(result.rows.data() + index) = {
                (algorithms + index)->name, Median(times, series.size()),
                upperQuartile - lowerQuartile, 0.0, meanMilliseconds
            };
        }

        const double baseMedian = (result.rows.data() + 1)->medianMicroseconds;

        for (BenchmarkRow &row : result.rows)
            row.baseRatio = baseMedian / row.medianMicroseconds;
    }

    double Median(const double *const sorted, const std::size_t count)
    {
        const std::size_t middle = count / 2;
        return (*(sorted + (count - 1) / 2) + *(sorted + middle)) / 2;
    }
}
