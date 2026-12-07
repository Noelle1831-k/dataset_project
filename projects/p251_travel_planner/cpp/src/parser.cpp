#include "app.hpp"

#include <cctype>

namespace tp {

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(line[i]);
        if (std::isspace(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(line[i]);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool validName(const std::string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (alnum || ch == '_') {
            continue;
        }
        return false;
    }
    char first = token[0];
    bool starts = (first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') ||
                  (first >= '0' && first <= '9');
    return starts;
}

bool parseInteger(const std::string &token, long long &value) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        start = 1;
        if (token.size() == 1) {
            return false;
        }
    }
    long long acc = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
    }
    value = negative ? -acc : acc;
    return true;
}

const std::vector<std::string> &allModes() {
    static const std::vector<std::string> modes = {"WALK", "BUS", "TRAIN", "FLY"};
    return modes;
}

bool parseMode(const std::string &token, std::string &mode) {
    const std::vector<std::string> &modes = allModes();
    for (size_t i = 0; i < modes.size(); i += 1) {
        if (modes[i] == token) {
            mode = token;
            return true;
        }
    }
    return false;
}

bool parsePref(const std::string &token, std::string &pref) {
    static const std::vector<std::string> prefs = {"FAST", "CHEAP", "BAL"};
    for (size_t i = 0; i < prefs.size(); i += 1) {
        if (prefs[i] == token) {
            pref = token;
            return true;
        }
    }
    return false;
}

}  // namespace tp
