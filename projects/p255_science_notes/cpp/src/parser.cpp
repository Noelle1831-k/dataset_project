#include "app.hpp"

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t position = 0;
    try {
        value = std::stoll(text, &position);
    } catch (...) {
        return false;
    }
    return position == text.size();
}

bool validKey(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool scoreArg(const std::string &text, int &value, std::string &error) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        error = "ERR BAD_INT";
        return false;
    }
    if (parsed < 0 || parsed > 1000) {
        error = "ERR RANGE";
        return false;
    }
    value = static_cast<int>(parsed);
    error.clear();
    return true;
}

std::string textArg(const std::vector<std::string> &args, int start) {
    if (static_cast<int>(args.size()) <= start) {
        return "-";
    }
    std::string text;
    for (int i = start; i < static_cast<int>(args.size()); ++i) {
        if (i > start) {
            text.push_back(' ');
        }
        text += args[i];
    }
    return text;
}
