#include "individual.h"
#include "text.h"
// индивидуальное задание: удаление дубликатов слов
std::vector<std::string> removeDuplicates(
    const std::vector<std::string>& words){
    std::vector<std::string> result;
    for (std::size_t i = 0; i < words.size(); i++){
        bool isDuplicate = false;
        for (std::size_t j = 0; j < result.size(); j++){
            if (toLowerCase(words[i]) == toLowerCase(result[j])){
                isDuplicate = true;
                break;
            }
        }
        if (!isDuplicate){
            result.push_back(words[i]);
        }
    }
    return result;
}