#pragma once

#include <string>
#include <vector>

// Проверка символов
bool isPunctuation(char c);
bool isLetter(char c);
bool isDigit(char c);
bool isLower(char c);
bool isUpper(char c);

// Изменение регистра
char toLower(char c);
char toUpper(char c);
std::string toLowerCase(std::string word);

// Проверка входных данных
bool isValidText(const std::string& text);
bool validateWords(const std::vector<std::string>& words);

// Разбиение текста на слова
std::vector<std::string> extractWords(const std::string& text);

// Редактирование текста
std::string removeExtraSpaces(const std::string& text);
std::string removeExtraPunctuation(const std::string& text);
std::string correctCase(const std::string& text);

// Ввод и вывод текста
bool inputText(std::string& text, std::vector<std::string>& words);
void editText(const std::string& text);