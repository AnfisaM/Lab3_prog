#include "transformation.h"
#include "text.h"

#include <iostream>
#include <iomanip>

//замена первой буквы на прописную 
std::vector<std::string> capitalizeFirstLetter(const std::vector<std::string>& words){
    std::vector<std::string> result= words;
    for (std::size_t i=0; i< result.size(); i++){
        if (result[i].size()>0 && isLetter(result[i][0])){
            result[i][0]=toUpper(result[i][0]);
        }
    }
    return result;
}

//длина каждого слова
void printWordLengths(const std::vector<std::string>& words){
    for (std::size_t i=0; i< words.size(); i++){
        std::cout<< words[i]<< "-"<< words[i].size()<<" ";
    }
    std::cout<< '\n';
}

bool containsCharacter(const std::string& symbols, char c){
    for(std::size_t i=0; i<symbols.size(); i++){
        if (symbols[i]==c){
            return true;
        }
    }
    return false;
}

//удаление заданного набора символов
std::vector<std::string> removeCharacters(const std::vector<std::string>& words, const std::string& symbols){
    std::vector <std::string> result;
    for (std::size_t i=0; i< words.size(); i++){
        std::string newWord;
        for (std::size_t j=0; j<words[i].size(); j++){
            if (!containsCharacter(symbols, words[i][j])){
                newWord += words[i][j];
            }
        }
        if (newWord.size() > 0){
            result.push_back(newWord);
        }
    }
    return result;
}

std::vector<std::string> replaceDigits(const std::vector<std::string>& words){
    std::vector<std::string> result = words;
    for (std::size_t i=0; i<words.size(); i++){
        for (std::size_t j=0; j<words[i].size(); j++){
            if (isDigit(result[i][j]) && result[i][j]!='0'){
                result[i][j] = 'a' + (result[i][j] - '0') - 1;
            }
        }
    }
    return result;
}

//перенос ципр в конец слова 
std::vector<std::string> moveDigitsToEnd(const std::vector<std::string>& words){
    std::vector<std::string> result;
    for (std::size_t i=0; i<words.size(); i++){
        std::string letters;
        std::string digits;
        for (std::size_t j=0; j<words[i].size(); j++){
            if (isDigit(words[i][j])){
                digits+=words[i][j];
            }else if (isLetter(words[i][j])){
                letters+=words[i][j];
            }
        }
        result.push_back(letters + digits);
    }
    return result;
}

//вертикальный вывод каждого слова 
void verticalOut(const std::vector<std::string>& words){
    for (std::size_t i=0; i<words.size(); i++){
        for (std::size_t j=0; j<words[i].size(); j++){
            std::cout<< words[i][j]<<'\n';
        }
        std::cout<<" "<<'\n';
    }
}

//вывод в 2-3 колонки, выравнивание по правому краю
void printColumns(const std::vector<std::string>& words){
    int columns;
    if (words.size() <= 10){
        columns = 2;
    }else{
        columns = 3;
    }
    for (std::size_t i = 0; i < words.size(); i++){
        std::cout << std::right << std::setw(12) << words[i];
        if ((i + 1) % columns == 0){
            std::cout << '\n';
        }
    }
    if (words.size() % columns != 0){
        std::cout << '\n';
    }
}