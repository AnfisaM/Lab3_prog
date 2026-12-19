#pragma once

#include <string>
#include <vector>

// Замена первой буквы на прописную
std::vector<std::string> capitalizeFirstLetter(const std::vector<std::string>& words);

// Длина каждого слова
void printWordLengths(const std::vector<std::string>& words);

// Проверка наличия символа в заданном наборе
bool containsCharacter(const std::string& symbols, char c);

// Удаление заданного набора символов
std::vector<std::string> removeCharacters(const std::vector<std::string>& words,
                                          const std::string& symbols);

// Замена цифр буквами
std::vector<std::string> replaceDigits(const std::vector<std::string>& words);

// Перенос цифр в конец слова
std::vector<std::string> moveDigitsToEnd(const std::vector<std::string>& words);

// Вертикальный вывод слов
void verticalOut(const std::vector<std::string>& words);

// Вывод слов по колонкам
void printColumns(const std::vector<std::string>& words);