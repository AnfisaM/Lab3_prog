#pragma once

#include <string>
#include <vector>

// Обратный порядок слов
std::vector<std::string> reverseOrder(const std::vector<std::string>& words);

// Алфавитный порядок (сортировка вставками)
std::vector<std::string> insertionSort(const std::vector<std::string>& words);

// Слова без цифр
std::vector<std::string> wordsWithoutDigits(const std::vector<std::string>& words);

// Слова с повторяющимися буквами
std::vector<std::string> wordsWithRepeatLet(const std::vector<std::string>& words);

// Слова с повторяющейся первой буквой
std::vector<std::string> wordsWithRepeatedFirstLetter(const std::vector<std::string>& words);

// Группировка слов
std::vector<std::string> groupWords(const std::vector<std::string>& words);