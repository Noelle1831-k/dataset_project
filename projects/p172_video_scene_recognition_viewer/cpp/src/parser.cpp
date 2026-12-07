#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool isIdent(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    char first = text[0];
    bool firstOk = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
    if (!firstOk) {
        return false;
    }
    for (std::size_t i = 1; i < text.size(); ++i) {
        char ch = text[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool isTitle(const std::string &text) {
    if (text.empty() || text.size() > 20) {
        return false;
    }
    for (char ch : text) {
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, long long low, long long high, long long &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (std::size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long parsed = std::stoll(text);
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

std::string upperText(std::string text) {
    for (char &ch : text) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}
