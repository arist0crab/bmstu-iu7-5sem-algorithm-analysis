#include "testRunner.hpp"

#include <cstdlib>
#include <iostream>

int main()
{
    TestRunner tests;
    RunMultiplicationTests(tests);
    RunInputTests(tests);
    RunOutputTests(tests);
    return tests.Report();
}

int TestRunner::Report() const
{
    std::cout << "Пройдено тестов: " << passed << ", ошибок: " << failed << '\n';
    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

void TestRunner::RecordFailure(const std::string_view name, const std::string_view reason)
{
    ++failed;
    std::cerr << "Тест не пройден: " << name << ". " << reason << '\n';
}
