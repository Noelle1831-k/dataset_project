#include "app.hpp"

#include <cctype>
#include <sstream>

namespace app {

bool isInteger(const std::string &token) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (std::isdigit(static_cast<unsigned char>(token[i])) == 0) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &token, long long &value) {
    if (!isInteger(token)) {
        return false;
    }
    try {
        std::size_t used = 0;
        long long parsed = std::stoll(token, &used);
        if (used != token.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

int daysInMonth(int year, int month) {
    static const int table[12] = {31, 28, 31, 30, 31, 30,
                                  31, 31, 30, 31, 30, 31};
    bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    if (month == 2 && leap) {
        return 29;
    }
    return table[month - 1];
}

bool parseDate(const std::string &token, long long &value) {
    long long parsed = 0;
    if (!parseInteger(token, parsed)) {
        return false;
    }
    if (parsed < 19000101LL || parsed > 29991231LL) {
        return false;
    }
    int year = static_cast<int>(parsed / 10000);
    int month = static_cast<int>((parsed / 100) % 100);
    int day = static_cast<int>(parsed % 100);
    if (month < 1 || month > 12 || day < 1) {
        return false;
    }
    if (day > daysInMonth(year, month)) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseBounded(const std::string &token, long long low, long long high,
                  long long &value) {
    long long parsed = 0;
    if (!parseInteger(token, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string fieldName(const std::string &token) {
    if (token == "steps" || token == "sleep" ||
        token == "calories" || token == "stress") {
        return token;
    }
    return "";
}

}
