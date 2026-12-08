#pragma once

#include "benchmark.hpp"

void PrintMenu(const AlgorithmList &algorithms);
void PrintPrompt(const std::string_view prompt);
void PrintMatrix(const Matrix &matrix);
void PrintError(const std::string_view error);
void PrintBenchmarkHeader();
void PrintBenchmarkResult(const BenchmarkResult &result);
