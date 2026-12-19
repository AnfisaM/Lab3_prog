#include "benchmark.h"
#include "search.h"
#include "text.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <stdexcept>


// чтение тестовых файлов
std::string readTestFile(const std::string& filename){
    std::ifstream file(filename);
    std::string text;
    char c;

    if (!file.is_open()){
        std::cerr << "Не удалось открыть файл "
                  << filename << '\n';
        return "";
    }

    while (file.get(c)){
        text += c;
    }

    return text;
}

// измерение среднего времени работы алгоритма
double measureTime(const std::string& text, const std::string& pattern,
    int repetitions,
    std::vector<int> (*searchFunction)(
        const std::string&, const std::string&))
{
    if (repetitions <= 0){
        throw std::invalid_argument("Количество повторений должно быть положительным");
    }
    auto start = std::chrono::steady_clock::now();

    for (int i = 0; i < repetitions; i++){
        searchFunction(text, pattern);
    }

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::micro> duration = end - start;

    return duration.count() / repetitions;
}

// Проверка граничных случаев
bool checkBoundaryCases(){
    std::string text = "aaaaa";
    std::string pattern = "aa";

    std::vector<int> expected = {0, 1, 2, 3};

    if (linearSearch(text, pattern) != expected ||
        KMPSearch(text, pattern) != expected ||
        boyerMooreSearch(text, pattern) != expected){
        std::cout << "Ошибка поиска перекрывающихся вхождений\n";
        return false;
    }

    if (removeExtraSpaces("word , word") != "word , word" ||
        removeExtraSpaces("word .") != "word."){
        std::cout << "Ошибка обработки пробелов\n";
        return false;
    }

    if (removeExtraPunctuation("word...") != "word..." ||
        removeExtraPunctuation("word!!!") != "word!"){
        std::cout << "Ошибка обработки знаков препинания\n";
        return false;
    }

    return true;
}

// сравнение скорости алгоритмов поиска
void compareAlgorithms(){
        if (!checkBoundaryCases()){
        return;
    }
    std::cout << "Граничные тесты успешно пройдены.\n";
    std::vector<std::string> filenames = {
        "test1.txt",
        "test2.txt",
        "test3.txt"
    };
    std::vector<std::string> patterns = {
        "the",
        "Alice",
        "White Rabbit"
    };
    std::cout << "\nСравнение алгоритмов поиска\n";
    std::cout << "Среднее время в микросекундах\n\n";
    std::cout << std::left
              << std::setw(12) << "Text"
              << std::setw(16) << "Pattern"
              << std::setw(8)  << "Length"
              << std::setw(14) << "Linear"
              << std::setw(14) << "KMP"
              << std::setw(14) << "Boyer-Moore"
              << std::setw(10) << "Matches"
              << "Check" << '\n';

    std::cout << std::string(94, '-') << '\n';
    for (std::size_t i = 0; i < filenames.size(); i++){
        std::string text = readTestFile(filenames[i]);
        if (text.empty()){
            continue;
        }
        int repetitions;

        if (text.size() <= 10000){
            repetitions = 1000;
        }else{
            repetitions = 100;
        }
        for (std::size_t j = 0; j < patterns.size(); j++){
            std::string pattern = patterns[j];

            // Получение позиций вхождений
            std::vector<int> linearResult =
                linearSearch(text, pattern);

            std::vector<int> kmpResult =
                KMPSearch(text, pattern);

            std::vector<int> bmResult =
                boyerMooreSearch(text, pattern);

            // Проверка совпадения результатов
            bool equal = (linearResult == kmpResult &&
                          kmpResult == bmResult);

            // Измерение времени
            double linearTime = measureTime(
                text, pattern, repetitions, linearSearch);

            double kmpTime = measureTime(
                text, pattern, repetitions, KMPSearch);

            double bmTime = measureTime(
                text, pattern, repetitions, boyerMooreSearch);

            // Вывод строки таблицы
            std::cout << std::fixed << std::setprecision(3)
                      << std::setw(12) << text.size()
                      << std::setw(16) << pattern
                      << std::setw(8)  << pattern.size()
                      << std::setw(14) << linearTime
                      << std::setw(14) << kmpTime
                      << std::setw(14) << bmTime
                      << std::setw(10) << linearResult.size()
                      << (equal ? "OK" : "ERROR") << '\n';
        }

        std::cout << std::string(94, '-') << '\n';
    }

    std::cout << std::right << std::defaultfloat
              << std::setprecision(6);
}