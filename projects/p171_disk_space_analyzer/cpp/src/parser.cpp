#include "app.hpp"

#include <cctype>
#include <string>
#include <vector>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool validLabel(const std::string &text, std::size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '.' && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parseUint(const std::string &token, long long &out) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (value > kMaxSize) {
        return false;
    }
    out = value;
    return true;
}

bool parseCount(const std::string &token, long long limit, int &out) {
    long long value = 0;
    if (!parseUint(token, value)) {
        return false;
    }
    if (value < 1 || value > limit) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

void classify(const std::string &line, std::string &verb, std::vector<std::string> &args) {
    std::vector<std::string> parts = tokenize(line);
    verb.clear();
    args.clear();
    if (parts.empty()) {
        return;
    }
    verb = parts[0];
    for (std::size_t i = 1; i < parts.size(); ++i) {
        args.push_back(parts[i]);
    }
}
