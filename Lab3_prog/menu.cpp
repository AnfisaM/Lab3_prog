#include "menu.h"
#include "selection.h"
#include "transformation.h"

#include <iostream>
#include <limits>

void printWords(const std::vector <std::string> & words){
    for (std::size_t i=0; i< words.size(); i++){
        std::cout << words[i]<< " ";
    }
    std::cout<<'\n';
}
void printMainMenu(){
    std::cout << "\nГЛАВНОЕ МЕНЮ:\n\n";
    std::cout << "  1. Ввод новой последовательности\n";
    std::cout << "  2. Редактирование текста\n";
    std::cout << "  3. Выборка слов\n";
    std::cout << "  4. Преобразование слов\n";
    std::cout << "  5. Поиск подстроки\n";
    std::cout << "  6. Сравнение алгоритмов поиска\n";
    std::cout << "  7. Индивидуальное задание\n";
    std::cout << "\n  0. Выход\n\n";
    std::cout << "> ";
}

// Меню выборки слов
void printSelectionMenu(){
    std::cout << "\nВыборка слов:\n\n";
    std::cout << "  1. Обратный порядок слов\n";
    std::cout << "  2. Алфавитный порядок\n";
    std::cout << "  3. Слова без цифр\n";
    std::cout << "  4. Слова с повторяющимися буквами\n";
    std::cout << "  5. Слова с повторяющейся первой буквой\n";
    std::cout << "  6. Группировка слов\n";
    std::cout << "\n  0. Вернуться в главное меню\n\n";
    std::cout << "> ";
}

// Меню преобразования слов
void printTransformationMenu(){
    std::cout << "\nПреобразование слов:\n\n";
    std::cout << "  1. Замена первой буквы на прописную\n";
    std::cout << "  2. Длина каждого слова\n";
    std::cout << "  3. Удаление заданных символов\n";
    std::cout << "  4. Замена цифр буквами\n";
    std::cout << "  5. Перенос цифр в конец слова\n";
    std::cout << "  6. Вертикальный вывод слов\n";
    std::cout << "  7. Вывод слов по колонкам\n";
    std::cout << "\n  0. Вернуться в главное меню\n\n";
    std::cout << "> ";
}

// Обработка меню выборки слов
void selectionMenu(const std::vector<std::string>& words){
    while (true){
        printSelectionMenu();

        int choice;

        if (!(std::cin >> choice)){
            if (std::cin.eof()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Необходимо ввести число!\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice){
            case 1:
                std::cout << "Обратный порядок слов:\n";
                printWords(reverseOrder(words));
                break;

            case 2:
                std::cout << "Алфавитный порядок:\n";
                printWords(insertionSort(words));
                break;

            case 3:
                std::cout << "Слова без цифр:\n";
                printWords(wordsWithoutDigits(words));
                break;

            case 4:
                std::cout << "Слова с повторяющимися буквами:\n";
                printWords(wordsWithRepeatLet(words));
                break;

            case 5:
                std::cout << "Слова с повторяющейся первой буквой:\n";
                printWords(wordsWithRepeatedFirstLetter(words));
                break;

            case 6:
                std::cout << "Группировка слов:\n";
                printWords(groupWords(words));
                break;

            case 0:
                return;

            default:
                std::cout << "Некорректный выбор!\n";
        }
    }
}

// Обработка меню преобразования слов
void transformationMenu(const std::vector<std::string>& words){
    while (true){
        printTransformationMenu();

        int choice;

        if (!(std::cin >> choice)){
            if (std::cin.eof()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Необходимо ввести число!\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice){
            case 1:
                std::cout << "Замена первой буквы на прописную:\n";
                printWords(capitalizeFirstLetter(words));
                break;

            case 2:
                std::cout << "Длина каждого слова:\n";
                printWordLengths(words);
                break;

            case 3:{
                std::string symbols;
                std::cout << "Введите символы для удаления: ";
                std::getline(std::cin, symbols);

                std::cout << "Результат удаления символов:\n";
                printWords(removeCharacters(words, symbols));
                break;
            }

            case 4:
                std::cout << "Замена цифр буквами:\n";
                printWords(replaceDigits(words));
                break;

            case 5:
                std::cout << "Перенос цифр в конец слова:\n";
                printWords(moveDigitsToEnd(words));
                break;

            case 6:
                std::cout << "Вертикальный вывод каждого слова:\n";
                verticalOut(words);
                break;

            case 7:
                std::cout << "Вывод слов по колонкам:\n";
                printColumns(words);
                break;

            case 0:
                return;

            default:
                std::cout << "Некорректный выбор!\n";
        }
    }
}