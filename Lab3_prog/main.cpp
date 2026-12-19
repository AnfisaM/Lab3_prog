#include <iostream>
#include <string>
#include <vector>
#include <limits>

#include "text.h"
#include "menu.h"
#include "search.h"
#include "benchmark.h"
#include "individual.h"

int main(){
    std::string text;
    std::vector<std::string> words;
    int choice;

    while (true){
        printMainMenu();
        if (!(std::cin >> choice)){
            if (std::cin.eof()){
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Необходимо ввести число!\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // Проверка наличия исходного текста
        if (words.empty() && (choice == 2 || choice == 3 ||
                              choice == 4 || choice == 5 ||
                              choice == 7)){
            std::cout << "Сначала введите последовательность слов!\n";
            continue;
        }
        switch (choice){
            case 1:
                inputText(text, words);
                break;

            case 2:
                editText(text);
                break;

            case 3:
                selectionMenu(words);
                break;

            case 4:
                transformationMenu(words);
                break;

            case 5:
                searchSubstring(text);
                break;

            case 6:
                compareAlgorithms();
                break;

            case 7:
                std::cout << "\nУдаление дубликатов слов:\n";
                printWords(removeDuplicates(words));
                break;

            case 0:
                std::cout << "Завершение программы.\n";
                return 0;

            default:
                std::cout << "Некорректный выбор!\n";
        }
    }
    return 0;
}