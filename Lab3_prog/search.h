#pragma once

#include <string>
#include <vector>

// Наивный поиск подстроки
std::vector<int> linearSearch(const std::string& T,
                              const std::string& P);

// Вывод позиций вхождений
void printPositions(const std::vector<int>& positions);

// Построение префикс-функции КМП
std::vector<int> computeLPSArray(const std::string& pat);

// Алгоритм Кнута-Морриса-Пратта
std::vector<int> KMPSearch(const std::string& txt,
                           const std::string& pat);

// Построение таблицы плохого символа
std::vector<int> buildBadCharTable(const std::string& pattern);

// Алгоритм Бойера-Мура
std::vector<int> boyerMooreSearch(const std::string& text,
                                  const std::string& pattern);

// Поиск подстроки тремя алгоритмами
void searchSubstring(const std::string& text);