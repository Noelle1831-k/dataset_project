#include "app.hpp"

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

std::string trimText(const std::string &line) {
    int begin = 0;
    int end = static_cast<int>(line.size());
    while (begin < end && isSpaceChar(line[begin])) {
        begin += 1;
    }
    while (end > begin && isSpaceChar(line[end - 1])) {
        end -= 1;
    }
    return line.substr(static_cast<std::size_t>(begin), static_cast<std::size_t>(end - begin));
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string text = trimText(line);
    std::size_t idx = 0;
    while (idx < text.size()) {
        while (idx < text.size() && isSpaceChar(text[idx])) {
            idx += 1;
        }
        std::size_t start = idx;
        while (idx < text.size() && !isSpaceChar(text[idx])) {
            idx += 1;
        }
        if (idx > start) {
            tokens.push_back(text.substr(start, idx - start));
        }
    }
    return tokens;
}

bool isWord(const std::string &text, int maxLen) {
    int size = static_cast<int>(text.size());
    if (size < 1 || size > maxLen) {
        return false;
    }
    char first = text[0];
    bool leadLetter = (first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z');
    if (!leadLetter) {
        return false;
    }
    for (int idx = 1; idx < size; ++idx) {
        char ch = text[static_cast<std::size_t>(idx)];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        bool mark = ch == '_' || ch == '-';
        if (!letter && !digit && !mark) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, long long &value) {
    if (text.size() == 0) {
        return false;
    }
    std::size_t idx = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        idx = 1;
    }
    if (idx >= text.size()) {
        return false;
    }
    long long acc = 0;
    while (idx < text.size()) {
        char ch = text[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 1000000000000LL) {
            return false;
        }
        idx += 1;
    }
    value = sign * acc;
    return true;
}

bool parseId(const std::string &text, int &value) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > 1000000000LL) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

std::string commandOf(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string verb = tokens[0];
    for (std::size_t idx = 0; idx < verb.size(); ++idx) {
        if (verb[idx] >= 'a' && verb[idx] <= 'z') {
            verb[idx] = static_cast<char>(verb[idx] - 32);
        }
    }
    return verb;
}
