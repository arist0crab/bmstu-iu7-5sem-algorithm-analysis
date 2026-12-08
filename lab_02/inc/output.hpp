#pragma once

#include <filesystem>
#include <iosfwd>
#include <span>

#include "benchmark.hpp"

void PrintMenu(const AlgorithmList &algorithms);
void PrintPrompt(const std::string_view prompt);
void PrintMatrix(const Matrix &matrix);
void PrintError(const std::string_view error);
void PrintBenchmarkHeader();
void PrintBenchmarkResult(const BenchmarkResult &result);
void WriteBenchmarkCsv(std::ostream &output, const std::span<const BenchmarkResult> results);
std::filesystem::path SaveBenchmarkTables(const std::span<const BenchmarkResult> even,
                                          const std::span<const BenchmarkResult> odd);
void PrintBenchmarkLocation(const std::filesystem::path &directory);
