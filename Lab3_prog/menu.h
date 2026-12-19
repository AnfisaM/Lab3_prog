#pragma once

#include <string>
#include <vector>

// Вывод списка слов
void printWords(const std::vector<std::string>& words);

// Отображение меню
void printMainMenu();
void printSelectionMenu();
void printTransformationMenu();

// Обработка выбора пользователя
void selectionMenu(const std::vector<std::string>& words);
void transformationMenu(const std::vector<std::string>& words);