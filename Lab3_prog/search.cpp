#include "search.h"

#include <iostream>
#include <algorithm>

//линейный поиск подстроки 
std::vector<int> linearSearch(const std::string& T, const std::string& P){
    std::vector<int> results; 
    int n= T.length();
    int m= P.length();
    if (m == 0 || m > n){
        return results;
    }

    for (int i=0; i<= n-m; ++i){
        int j;
        for (j=0; j<m; ++j){
            
            if (T[i+j]!= P[j]){
                break;
            }
        }
        if (j==m){
            results.push_back(i);
        }
    }
    return results;
}

void printPositions(const std::vector<int>& positions){
    if (positions.empty()){
        std::cout << "Вхождений нет\n";
        return;
    }

    for (std::size_t i = 0; i < positions.size(); i++){
        std::cout << positions[i] << " ";
    }
    std::cout << '\n';
}

//префикс-фуекции кмп
std::vector<int> computeLPSArray(const std::string& pat){
    int m=pat.size();
    std::vector<int> lps(m);
    if (m == 0){
        return lps;
    }
    int len=0;
    lps[0]=0;
    int i=1;

    while(i<m){
        if (pat[i]==pat[len]){
            len++;
            lps[i]=len;
            i++;
        }else {
            if (len!=0){
                len=lps[len-1];
            }else{
                lps[i]=0;
                i++;
            }
        }
    }
    return lps;
}

// Алгоритм поиска КМП
std::vector<int> KMPSearch(const std::string& txt, const std::string& pat) {
    std::vector<int> results;
    int n = txt.size();
    int m = pat.size();

    if (m == 0 || m > n){
        return results;
    }
    
    std::vector<int> lps = computeLPSArray(pat);
    int i = 0; 
    int j = 0;

    while (i < n) {
        if (pat[j] == txt[i]) {
            i++;
            j++;
        }
        
        if (j == m) {
            results.push_back(i - j);
            j = lps[j - 1]; // ищем следующее вхождение
        } else if (i < n && pat[j] != txt[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    return results;
}

std::vector<int> buildBadCharTable(const std::string& pattern) {
    std::vector<int> badChar(256, -1); 
    for (int i = 0; i < static_cast<int>(pattern.size()); i++) {
        badChar[(unsigned char)pattern[i]] = i; 
    }
    return badChar;
}

std::vector<int> boyerMooreSearch(const std::string& text, const std::string& pattern) {
    std::vector<int> results;
    int n = text.size();
    int m = pattern.size();

    if (m == 0 || m > n){
        return results;
    }
    
    std::vector<int> badChar = buildBadCharTable(pattern);
    
    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        
        // Двигаемся справа налево по шаблону
        while (j >= 0 && pattern[j] == text[s + j]) {
            j--;
        }
        
        if (j < 0) {
            results.push_back(s);
            s += (s + m < n) ? m - badChar[(unsigned char)text[s + m]] : 1;
        } else {
            int shift = std::max(1, j - badChar[(unsigned char)text[s + j]]);
            s += shift;
        }
    }
    return results;
}
// Поиск подстроки тремя алгоритмами
void searchSubstring(const std::string& text){
    std::string pattern;

    std::cout << "Введите подстроку для поиска: ";

    if (!std::getline(std::cin, pattern)){
        return;
    }

    while (pattern.empty()){
        std::cout << "Подстрока не может быть пустой. Повторите ввод: ";

        if (!std::getline(std::cin, pattern)){
            return;
        }
    }

    std::vector<int> linearResult = linearSearch(text, pattern);
    std::vector<int> kmpResult = KMPSearch(text, pattern);
    std::vector<int> bmResult = boyerMooreSearch(text, pattern);

    std::cout << "Наивный поиск:\n";
    printPositions(linearResult);

    std::cout << "Поиск КМП:\n";
    printPositions(kmpResult);

    std::cout << "Поиск Бойера-Мура:\n";
    printPositions(bmResult);

    if (linearResult == kmpResult && kmpResult == bmResult){
        std::cout << "Результаты всех алгоритмов совпадают.\n";
    }else{
        std::cout << "Результаты алгоритмов различаются!\n";
    }
}