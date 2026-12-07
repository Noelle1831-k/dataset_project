#include "app.hpp"

namespace sm {

bool tokenize(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::size_t pos = 0;
    while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' ||
                                 line[pos] == '\r' || line[pos] == '\n')) {
        pos += 1;
    }
    while (pos < line.size()) {
        std::size_t start = pos;
        while (pos < line.size() && !(line[pos] == ' ' || line[pos] == '\t' ||
                                      line[pos] == '\r' || line[pos] == '\n')) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' ||
                                     line[pos] == '\r' || line[pos] == '\n')) {
            pos += 1;
        }
    }
    return !tokens.empty();
}

std::string commandName(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string name = tokens[0];
    for (std::size_t i = 0; i < name.size(); i += 1) {
        if (name[i] >= 'a' && name[i] <= 'z') {
            name[i] = static_cast<char>(name[i] - 'a' + 'A');
        }
    }
    return name;
}

bool isIdChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

bool isValidId(const std::string &text) {
    if (text.empty() || text.size() > static_cast<std::size_t>(ID_MAX_LEN)) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (!isIdChar(text[i])) {
            return false;
        }
    }
    return true;
}

bool parseIntStrict(const std::string &text, long long &out) {
    std::size_t pos = 0;
    long long sign = 1;
    if (text.empty()) {
        return false;
    }
    if (text[0] == '-' || text[0] == '+') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        pos += 1;
    }
    out = sign * value;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool parseIntArg(const std::vector<std::string> &tokens, std::size_t index,
                 long long low, long long high, long long &out, std::string &err) {
    if (index >= tokens.size()) {
        err = "ERR ARGS";
        return false;
    }
    long long value = 0;
    if (!parseIntStrict(tokens[index], value)) {
        err = "ERR ARGS";
        return false;
    }
    if (!inRange(value, low, high)) {
        err = "ERR RANGE";
        return false;
    }
    out = value;
    err.clear();
    return true;
}

bool parseIdArg(const std::vector<std::string> &tokens, std::size_t index,
                std::string &out, std::string &err) {
    if (index >= tokens.size()) {
        err = "ERR ARGS";
        return false;
    }
    if (!isValidId(tokens[index])) {
        err = "ERR ARGS";
        return false;
    }
    out = tokens[index];
    err.clear();
    return true;
}

}  // namespace sm
