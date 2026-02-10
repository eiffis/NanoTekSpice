#include "utils.hpp"

#include <fstream>
#include <sstream>

std::vector<std::string> Utils::split(const std::string &str, const char separator)
{
    std::vector<std::string> wordArray;
    std::string word;
    std::stringstream stream(str);

    while (std::getline(stream, word, separator))
        if (!word.empty())
            wordArray.push_back(word);
    
    return wordArray;
}