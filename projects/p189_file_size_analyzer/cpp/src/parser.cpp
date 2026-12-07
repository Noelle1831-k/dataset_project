#include "app.hpp"

bool isDigit(char ch) { return ch >= '0' && ch <= '9'; }

bool isAlpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool isAlnum(char ch) { return isDigit(ch) || isAlpha(ch); }

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    bool started = false;
    for (int i = 0; i < (int)line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (started) {
                parts.push_back(current);
                current.clear();
                started = false;
            }
        } else {
            current.push_back(ch);
            started = true;
        }
    }
    if (started) {
        parts.push_back(current);
    }
    return parts;
}

bool parseInteger(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= (int)text.size()) {
        return false;
    }
    long long value = 0;
    while (index < (int)text.size()) {
        char ch = text[index];
        if (!isDigit(ch)) {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
        index += 1;
    }
    out = negative ? -value : value;
    return true;
}

bool parseSize(const std::string &text, long long &out) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return false;
    }
    if (value < 0 || value > MAX_SIZE) {
        return false;
    }
    out = value;
    return true;
}

bool parseCount(const std::string &text, long long &out) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return false;
    }
    if (value < 0 || value > MAX_COUNT) {
        return false;
    }
    out = value;
    return true;
}

bool validId(const std::string &text) {
    if (text.empty() || (int)text.size() > MAX_ID_LEN) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i += 1) {
        char ch = text[i];
        if (!(isAlnum(ch) || ch == '_' || ch == '.' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool validPath(const std::string &text) {
    if (text.empty() || (int)text.size() > MAX_PATH_LEN) {
        return false;
    }
    if (text == "/") {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i += 1) {
        char ch = text[i];
        if (!(isAlnum(ch) || ch == '.' || ch == '_' || ch == '/' || ch == '-')) {
            return false;
        }
    }
    return true;
}

std::string extOf(const std::string &path) {
    int slash = -1;
    for (int i = 0; i < (int)path.size(); i += 1) {
        if (path[i] == '/') {
            slash = i;
        }
    }
    std::string base = slash >= 0 ? path.substr(slash + 1) : path;
    int dot = -1;
    for (int i = 0; i < (int)base.size(); i += 1) {
        if (base[i] == '.') {
            dot = i;
        }
    }
    if (dot <= 0 || dot + 1 >= (int)base.size()) {
        return "(none)";
    }
    std::string out;
    for (int i = dot + 1; i < (int)base.size(); i += 1) {
        char ch = base[i];
        if (ch >= 'A' && ch <= 'Z') {
            out.push_back((char)(ch - 'A' + 'a'));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}
