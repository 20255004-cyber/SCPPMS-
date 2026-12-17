#ifndef DATE_UTILS_H
#define DATE_UTILS_H

#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace dateutil {

inline bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    int year, month, day;
    char dash1, dash2;

    std::istringstream ss(date);
    if (!(ss >> year >> dash1 >> month >> dash2 >> day))
        return false;

    if (dash1 != '-' || dash2 != '-' || month < 1 || month > 12)
        return false;

    std::tm t = {};
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    t.tm_isdst = -1;

    std::time_t value = std::mktime(&t);

    std::tm* result = std::localtime(&value);

    return result &&
           result->tm_year == year - 1900 &&
           result->tm_mon == month - 1 &&
           result->tm_mday == day;
}

inline std::string addDays(const std::string& date, int days) {
    if (!isValidDate(date))
        throw std::invalid_argument("Invalid date");

    int year, month, day;
    char dash;

    std::istringstream ss(date);
    ss >> year >> dash >> month >> dash >> day;

    std::tm t = {};
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day + days;

    std::mktime(&t);

    std::ostringstream out;
    out << std::put_time(&t, "%Y-%m-%d");
    return out.str();
}

inline std::string today() {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);

    std::ostringstream out;
    out << std::put_time(t, "%Y-%m-%d");
    return out.str();
}

inline std::string nowTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);

    std::ostringstream out;
    out << std::put_time(t, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

}

#endif
