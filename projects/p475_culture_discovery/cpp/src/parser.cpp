#include "app.hpp"

#include <cctype>
#include <exception>

static bool idChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

static bool regionChar(char ch) {
    if (idChar(ch)) {
        return true;
    }
    return ch == '-';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(
                   static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && std::isspace(
                   static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 20) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (!idChar(text[i])) {
            return false;
        }
    }
    return true;
}

bool validTitle(const std::string &text) {
    return !text.empty() && text.size() <= 40;
}

bool validRegion(const std::string &text) {
    if (text.empty() || text.size() > 20) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (!regionChar(text[i])) {
            return false;
        }
    }
    return true;
}

bool isKind(const std::string &text) {
    return text == "food" || text == "fashion" ||
           text == "tradition" || text == "music";
}

bool isField(const std::string &text) {
    return text == "title" || text == "region" || text == "kind" ||
           text == "quality" || text == "popularity" || text == "visits";
}

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+') {
        start = 1;
        if (text.size() == 1) {
            return false;
        }
    } else if (text[0] == '-') {
        return false;
    }
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    try {
        size_t used = 0;
        value = std::stoll(text, &used);
        return used == text.size();
    } catch (const std::exception &) {
        return false;
    }
}

IntResult parseQuality(const std::string &text) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return {false, 0, "BAD_INT"};
    }
    if (value < 0 || value > 100) {
        return {false, 0, "RANGE"};
    }
    return {true, value, ""};
}

IntResult parseVisits(const std::string &text) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return {false, 0, "BAD_INT"};
    }
    if (value < 0 || value > 1000000000LL) {
        return {false, 0, "RANGE"};
    }
    return {true, value, ""};
}

IntResult parseCount(const std::string &text, long long upper) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return {false, 0, "BAD_INT"};
    }
    if (value < 0 || value > upper) {
        return {false, 0, "RANGE"};
    }
    return {true, value, ""};
}

std::string upperCommand(const std::string &text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        char ch = result[i];
        if (ch >= 'a' && ch <= 'z') {
            result[i] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}
