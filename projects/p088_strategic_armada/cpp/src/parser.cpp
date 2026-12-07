#include "app.hpp"

#include <cctype>

const std::size_t MAX_TOKEN_LEN = 64;
const std::size_t MAX_INT_DIGITS = 9;

std::vector<std::string> tokenize(const std::string &line, bool &ok) {
    std::vector<std::string> fields;
    ok = true;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        std::string token = line.substr(start, i - start);
        if (token.size() > MAX_TOKEN_LEN) {
            ok = false;
            fields.clear();
            return fields;
        }
        fields.push_back(token);
    }
    return fields;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 8) {
        return false;
    }
    for (char ch : text) {
        bool digit = (ch >= '0' && ch <= '9');
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !alpha) {
            return false;
        }
    }
    return true;
}

bool parseIntToken(const std::string &text, long long &value) {
    if (text.empty() || text.size() > MAX_INT_DIGITS) {
        return false;
    }
    std::size_t index = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long acc = 0;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + static_cast<long long>(ch - '0');
    }
    value = sign * acc;
    return true;
}

bool parseBounded(const std::string &text, long long low, long long high, long long &value) {
    long long parsed = 0;
    if (!parseIntToken(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseSector(const std::string &text, int &value) {
    if (text == "*") {
        value = -1;
        return true;
    }
    long long parsed = 0;
    if (!parseBounded(text, SECTOR_MIN, SECTOR_MAX, parsed)) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseClass(const std::string &text, std::string &cls) {
    if (text.empty() || text.size() > 8) {
        return false;
    }
    cls.clear();
    for (char ch : text) {
        if (ch >= 'a' && ch <= 'z') {
            cls.push_back(static_cast<char>(ch - 32));
        } else {
            cls.push_back(ch);
        }
    }
    return true;
}
