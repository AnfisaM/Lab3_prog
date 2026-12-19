#include "text.h"

#include <iostream>
#include <fstream>
#include <limits>

bool isPunctuation(char c){
    return c == '.' || c == ',' || c == '!' ||
           c == '?' || c == ';' || c == ':';
}
bool isLetter(char c){
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z');
}
bool isDigit(char c){
    return (c >= '0' && c <= '9');
}

bool isLower(char c){
    return c >= 'a' && c <= 'z';
}

bool isUpper(char c){
    return c >= 'A' && c <= 'Z';
}

char toLower(char c){
    if (isUpper(c)){
        return c + ('a' - 'A');
    }
    return c;
}

char toUpper(char c){
    if (isLower(c)){
        return c - ('a' - 'A');
    }
    return c;
}

//проверка корректности ввода
bool isValidText(const std::string& text){
    if (text.size()==0){
        std::cout<<"Вы ничего не ввели!"<<'\n';
        return false;
    }
    if (text[text.size() - 1]!='.'){
        std::cout<< "Вы забыли поставить точку в конце!"<<'\n';
        return false;
    }
    for (char c : text){
        if (!(isLetter(c) || isDigit(c) || isPunctuation(c) || c == ' ')){
            std::cout << "Недопустимый символ: " << c << '\n';
            return false;
        }
    }
    return true;
}
//убираем лишние пробелы 
std::string removeExtraSpaces(const std::string& text){
    std::string result;
    for (char c :text){
        if (c==' ' && result.size()>0 && result[result.size() - 1]!=' '){
            result+=c;
        }
        if (c=='.'){
            if (result.size()>0 && result[result.size() - 1]==' '){
                result.pop_back();
            }
            result+=c;
        }
        else if (c!=' '){
            result+=c;
        }
    }
    return result;
}
//формируем вектор слов
std::vector<std::string> extractWords(const std::string& text){
    std::vector<std::string> words;
    std::string currentWord;
    for (std::size_t i=0; i<text.size(); i++){
        if (isLetter(text[i]) || isDigit(text[i])){
            currentWord+=text[i];
        }else if (currentWord.size() > 0){
            words.push_back(currentWord);
            currentWord.clear();
        }
    }
    if (currentWord.size() > 0){
        words.push_back(currentWord);
    }
    return words;
}

//кол-во слов и длина 
bool validateWords(const std::vector<std::string>& words){
    const std::size_t MAX_WORDS = 50;
    const std::size_t MAX_WORD_LENGTH = 10;
    if (words.empty() || words.size() > MAX_WORDS){
        std::cout << "Количество слов должно быть от 1 до "
                  << MAX_WORDS << '\n';
        return false;
    }
    for (std::size_t i = 0; i < words.size(); i++){
        if (words[i].empty() || words[i].size() > MAX_WORD_LENGTH){
            std::cout << "Длина слова должна быть от 1 до "
                      << MAX_WORD_LENGTH << '\n';
            return false;
        }
    }
    return true;
}

//слияние повторяющихся знаков препинания 
std::string removeExtraPunctuation(const std::string& text){
    std::string result;
    for (std::size_t i=0; i< text.size(); i++){
        if (i+2<text.size() && (text[i]=='.' && text[i+1]=='.' && text[i+2]=='.')){
            result+="...";
            i+=2;
            while (i+1<text.size() && isPunctuation(text[i+1])){
                i++;
            }
        }
        else if (isPunctuation(text[i])){
            result+=text[i];
            while (i+1<text.size() && isPunctuation(text[i+1])){
                i++;
            }
        }
        else {
            result += text[i];
        }
    }
    return result;
}

// проверяем и меняем регистр
std::string correctCase(const std::string& text){
    std::string result;
    bool startOfWord = true;
    bool changeCase = false;

    for (char c: text){
        if (isPunctuation(c)|| c==' '){
            result+=c;
            startOfWord = true;
            changeCase = false;
        }
        else if (startOfWord){
            if (isLower(c)){
                result+=toUpper(c);
                changeCase=true;
            }
            else{
                result+=c;
            }
            startOfWord = false;
        
        } else{
            if (changeCase){
                result+=toLower(c);
            }else{
                result+=c;
            }
        }
    }
    return result;
}

std::string toLowerCase(std::string word){
    for (char& c : word){
        c = toLower(c);
    }
    return word;
}

bool inputText(std::string& text, std::vector<std::string>& words){
    std::cout << "Выберите способ ввода:\n";
    std::cout << "  1. Вручную\n";
    std::cout << "  2. Из файла\n";
    std::cout << "> ";

    int choice;

    if (!(std::cin >> choice)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Необходимо ввести число!\n";
        return false;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string newText;

    if (choice == 1){
        std::cout << "Введите последовательность слов: ";
        std::getline(std::cin, newText);

    }else if (choice == 2){
        std::ifstream file("input.txt");

        if (!file.is_open()){
            std::cerr << "Не удалось открыть файл\n";
            return false;
        }

        std::getline(file, newText);

    }else{
        std::cout << "Некорректный выбор\n";
        return false;
    }

    if (!isValidText(newText)){
        return false;
    }

    std::vector<std::string> newWords = extractWords(newText);

    if (!validateWords(newWords)){
        return false;
    }

    text = newText;
    words = newWords;

    std::cout << "Текст успешно сохранён!\n";
    return true;
}

// Редактирование текста
void editText(const std::string& text){
    std::string editedText = removeExtraSpaces(text);
    editedText = removeExtraPunctuation(editedText);
    editedText = correctCase(editedText);

    std::cout << "Исходный текст: " << text << '\n';
    std::cout << "Отредактированный текст: " << editedText << '\n';
}