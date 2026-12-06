#include "app.hpp"

namespace {
bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}
}

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' ||
                                   line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parseInt(const std::string& text, long long& out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < text.size(); ++i) {
        if (!isDigitChar(text[i])) {
            return false;
        }
        value = value * 10 + (text[i] - '0');
        if (value > 2147483648LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value > 2147483647LL || value < -2147483648LL) {
        return false;
    }
    out = value;
    return true;
}

bool parsePositive(const std::string& text, int& out) {
    long long value = 0;
    if (!parseInt(text, value) || value <= 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseNonNegative(const std::string& text, long long& out) {
    long long value = 0;
    if (!parseInt(text, value) || value < 0) {
        return false;
    }
    out = value;
    return true;
}

bool parsePercent(const std::string& text, long long& out) {
    long long value = 0;
    if (!parseInt(text, value) || value < 0 || value > 100) {
        return false;
    }
    out = value;
    return true;
}

bool parseTeam(const std::string& text, std::string& out) {
    if (text.empty() || text.size() > 30) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == ' ' || text[i] == '\t' || text[i] == '\r' ||
            text[i] == '\n') {
            return false;
        }
    }
    out = text;
    return true;
}

bool isField(const std::string& name) {
    return name == "team" || name == "goals" || name == "assists" ||
           name == "shots" || name == "possession";
}

bool isMutation(const std::string& name) {
    return name == "ADD" || name == "UPDATE" || name == "DELETE" ||
           name == "GOAL";
}

bool isCommand(const std::string& name) {
    return isMutation(name) || name == "QUERY" || name == "TOP" ||
           name == "STATS" || name == "UNDO";
}

bool validArity(std::size_t given, std::size_t expected) {
    return given == expected;
}
