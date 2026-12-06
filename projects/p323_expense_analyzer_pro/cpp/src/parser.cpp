#include "app.hpp"

#include <cctype>

namespace {
int sliceNumber(const std::string &text, std::size_t start, std::size_t length) {
    int value = 0;
    for (std::size_t i = start; i < start + length; i += 1) {
        value = value * 10 + (text[i] - '0');
    }
    return value;
}
}  // namespace

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               (line[index] == ' ' || line[index] == '\t' || line[index] == '\r')) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

std::string upperCase(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(std::toupper(result[i]));
    }
    return result;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validCategory(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < 'a' || text[i] > 'z') {
            return false;
        }
    }
    return true;
}

bool parseAmount(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    out = value;
    return true;
}

bool leapYear(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int daysInMonth(int year, int month) {
    int lengths[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && leapYear(year)) {
        return 29;
    }
    return lengths[month - 1];
}

bool parseDate(const std::string &text, long long &out) {
    if (text.size() != 8) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    int year = sliceNumber(text, 0, 4);
    int month = sliceNumber(text, 4, 2);
    int day = sliceNumber(text, 6, 2);
    if (year < 2000 || year > 2100) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > daysInMonth(year, month)) {
        return false;
    }
    out = static_cast<long long>(year) * 10000LL + month * 100LL + day;
    return true;
}

bool parseCount(const std::string &text, long long low, long long high, long long &out) {
    if (text.empty()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
    }
    if (value < low) {
        return false;
    }
    out = value;
    return true;
}
