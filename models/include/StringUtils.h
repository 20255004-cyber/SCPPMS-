#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace strutil {

inline std::string trim(const std::string& value) {
    size_t first = value.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";

    size_t last = value.find_last_not_of(" \t\n\r");
    return value.substr(first, last - first + 1);
}

inline std::string toUpper(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return std::toupper(c); });
    return value;
}

inline std::string sanitize(const std::string& value) {
    std::string result = trim(value);

    for (char& c : result) {
        if (c == '|' || c == '\n' || c == '\r')
            c = ' ';
    }

    return result;
}

inline std::vector<std::string> split(
    const std::string& value, char delimiter = '|') {

    std::vector<std::string> result;
    std::stringstream ss(value);
    std::string item;

    while (std::getline(ss, item, delimiter))
        result.push_back(item);

    return result;
}

}

#endif
