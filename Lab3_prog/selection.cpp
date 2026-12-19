#include "selection.h"
#include "text.h"

//обратный порядок слов 
std::vector<std::string> reverseOrder(const std::vector<std::string>& words){
    std::vector<std::string> reversedWords;
    for (std::size_t i = words.size(); i > 0; i--){
        reversedWords.push_back(words[i-1]);
    }
    return reversedWords;
}

//сортировка вставками алфавитный порядок 
std::vector<std::string> insertionSort(const std::vector<std::string> & words){
    std::vector<std::string> sortedWords = words;
    
    for (std::size_t i=1; i<sortedWords.size(); ++i){
        std::string key= sortedWords[i];
        int j=i-1;
        while (j >= 0 && toLowerCase(sortedWords[j]) > toLowerCase(key)){
            sortedWords[j+1]=sortedWords[j];
            j=j-1;
        }
        sortedWords[j+1]=key;
    }
    return sortedWords;
}

//слова без цифр
std::vector<std::string> wordsWithoutDigits(const std::vector<std::string>& words){
    std::vector<std::string> result;
    for(std::size_t i=0; i< words.size(); i++){
        bool hasDigit=false;
        for (std::size_t j=0; j< words[i].size(); j++){
            if (isDigit(words[i][j])){
                hasDigit=true;
                break;
            }
        }
        if (!hasDigit){
            result.push_back(words[i]);
            }
        }
    return result;
}

//слова с повторяющимися буквами
std::vector<std::string> wordsWithRepeatLet(const std::vector<std::string>& words){
    std::vector<std::string> result;
    for(std::size_t i=0; i< words.size(); i++){
        bool hasRepeat = false;
        std::string word = toLowerCase(words[i]);
        for (std::size_t j=0; j< word.size(); j++){
            for (std::size_t k = j + 1; k < word.size(); k++){
                if (isLetter(word[j]) && word[j]==word[k]){
                    hasRepeat = true;
                    break;
                }
            }
            if (hasRepeat){
                break;
            }  
        }
        if (hasRepeat){
            result.push_back(words[i]);
        }
    }
    return result;
}

//первая буква встречается еще 
std::vector<std::string> wordsWithRepeatedFirstLetter(const std::vector<std::string> & words){
    std::vector<std::string> result;
    for(std::size_t i=0; i< words.size(); i++){
        std::string word = toLowerCase(words[i]);
        for (std::size_t j=1; j< word.size(); j++){
            if (isLetter(word[j]) && word[0]==word[j]){
                result.push_back(words[i]);
                break;
            }
       }
    }
    return result; 
}

std::vector<std::string> groupWords(const std::vector<std::string>& words){
    std::vector<std::string> onlyLetters;
    std::vector<std::string> onlyDigits;
    std::vector<std::string> mixed;
    std::vector<std::string> result;
    for (std::size_t i=0; i<words.size(); i++){
        bool hasLetter = false;
        bool hasDigit = false;
        for (std::size_t j=0; j<words[i].size(); j++){
            if (isLetter(words[i][j])){
                hasLetter= true;
            }
            if (isDigit(words[i][j])){
                hasDigit= true;
            }
        }
        if (hasLetter && !hasDigit){
            onlyLetters.push_back(words[i]);
        } else if (!hasLetter && hasDigit){
            onlyDigits.push_back(words[i]);
        }else {
            mixed.push_back(words[i]);
        }

    }
    result.insert(result.end(), onlyLetters.begin(), onlyLetters.end());
    result.insert(result.end(), onlyDigits.begin(), onlyDigits.end());
    result.insert(result.end(), mixed.begin(), mixed.end());
    return result;
}