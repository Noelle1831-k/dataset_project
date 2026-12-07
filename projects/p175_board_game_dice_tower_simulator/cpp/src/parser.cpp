#include "app.hpp"

namespace app {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool isBlank(const std::string &line) {
    for (size_t i = 0; i < line.size(); i += 1) {
        if (!std::isspace(static_cast<unsigned char>(line[i]))) {
            return false;
        }
    }
    return true;
}

bool parseInt10(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    if (text[0] == '+' || text[0] == '-') {
        neg = text[0] == '-';
        i = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    long long acc = 0;
    for (; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + static_cast<long long>(ch - '0');
        if (acc > 1000000000000000000LL) {
            return false;
        }
    }
    value = neg ? -acc : acc;
    return true;
}

bool requireRange(const std::string &text, long long low, long long high, long long &value) {
    long long parsed = 0;
    if (!parseInt10(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseName(const std::string &text, std::string &value) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    value = text;
    return true;
}

std::string upperCopy(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[i])));
    }
    return out;
}

}  // namespace app
