#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() &&
               std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool parseInteger(const std::string &tok, int *out) {
    if (tok.empty() || tok.size() > 9) {
        return false;
    }
    std::size_t i = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    for (std::size_t k = i; k < tok.size(); k += 1) {
        if (tok[k] < '0' || tok[k] > '9') {
            return false;
        }
    }
    long value = std::strtol(tok.c_str(), nullptr, 10);
    *out = static_cast<int>(value);
    return true;
}

bool parseRange(const std::string &tok, int lo, int hi, int *out) {
    int value = 0;
    if (!parseInteger(tok, &value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = value;
    return true;
}

bool parseId(const std::string &tok, std::string *out) {
    if (tok.empty() || tok.size() > static_cast<std::size_t>(ID_MAX)) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (alnum || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    *out = tok;
    return true;
}

bool parseCategory(const std::string &tok, std::string *out) {
    if (tok.empty() || tok.size() > static_cast<std::size_t>(ID_MAX)) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (alnum || ch == '_') {
            continue;
        }
        return false;
    }
    *out = tok;
    return true;
}

std::string joinTitle(const std::vector<std::string> &tokens,
                      std::size_t start) {
    std::string title;
    for (std::size_t i = start; i < tokens.size(); i += 1) {
        if (!title.empty()) {
            title += " ";
        }
        title += tokens[i];
    }
    return title;
}
