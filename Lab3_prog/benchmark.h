#pragma once

#include <string>
#include <vector>

// Чтение тестового файла
std::string readTestFile(const std::string& filename);

// Измерение среднего времени работы алгоритма
double measureTime(
    const std::string& text,
    const std::string& pattern,
    int repetitions,
    std::vector<int> (*searchFunction)(
        const std::string&, const std::string&)
);

// Сравнение скорости алгоритмов поиска
void compareAlgorithms();