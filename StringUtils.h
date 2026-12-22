#ifndef ZOORK_STRINGUTILS_H
#define ZOORK_STRINGUTILS_H

#include <string>
#include <algorithm>
#include <vector>

namespace StringUtils {

inline std::string toLower(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

inline std::string joinWords(const std::vector<std::string>& words, size_t startIndex = 0) {
    std::string result;
    for (size_t i = startIndex; i < words.size(); ++i) {
        if (i > startIndex) result += " ";
        result += words[i];
    }
    return result;
}

} // namespace StringUtils

#endif //ZOORK_STRINGUTILS_H
