#pragma once

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <string_view>

class TestRunner
{
public:
    template<typename Test>
    void Run(const std::string_view name, const Test &test);

    template<typename Fixture>
    void Run(const std::string_view name, void (*const test)(const Fixture &), const Fixture &fixture);

    int Report() const;

private:
    void RecordFailure(const std::string_view name, const std::string_view reason);

    std::size_t passed = 0;
    std::size_t failed = 0;
};

void RunInputTests(TestRunner &tests);
void RunMultiplicationTests(TestRunner &tests);
void RunOutputTests(TestRunner &tests);

inline void Require(const bool condition, const std::string_view message)
{
    if (!condition)
        throw std::runtime_error(std::string(message));
}

template<typename Error, typename Action>
void RequireException(const Action &action)
{
    bool thrown = false;

    try
    {
        action();
    }
    catch (const Error &)
    {
        thrown = true;
    }

    Require(thrown, "Ожидаемое исключение не возникло.");
}

template<typename Test>
void TestRunner::Run(const std::string_view name, const Test &test)
{
    try
    {
        test();
        ++passed;
    }
    catch (const std::exception &error)
    {
        RecordFailure(name, error.what());
    }
    catch (...)
    {
        RecordFailure(name, "Неожиданное исключение.");
    }
}

template<typename Fixture>
void TestRunner::Run(const std::string_view name, void (*const test)(const Fixture &),
                     const Fixture &fixture)
{
    Run(name, std::bind_front(test, std::cref(fixture)));
}
