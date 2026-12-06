#include "app.hpp"

std::string trimText(const std::string &raw) {
    std::size_t begin = 0;
    std::size_t end = raw.size();
    while (begin < end) {
        char ch = raw[begin];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            begin += 1;
        } else {
            break;
        }
    }
    while (end > begin) {
        char ch = raw[end - 1];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            end -= 1;
        } else {
            break;
        }
    }
    return raw.substr(begin, end - begin);
}

void splitTokens(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size()) {
            char gap = line[index];
            if (gap == ' ' || gap == '\t' || gap == '\v' || gap == '\f' || gap == '\r') {
                index += 1;
            } else {
                break;
            }
        }
        std::size_t start = index;
        while (index < line.size()) {
            char body = line[index];
            if (body == ' ' || body == '\t' || body == '\v' || body == '\f' || body == '\r') {
                break;
            }
            index += 1;
        }
        if (index > start) {
            out.push_back(line.substr(start, index - start));
        }
    }
}

bool isWord(const std::string &token, int limit) {
    if (token.empty() || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool isId(const std::string &token) {
    return isWord(token, ID_LIMIT);
}

bool isName(const std::string &token) {
    return isWord(token, NAME_LIMIT);
}

bool parseIntStrict(const std::string &token, long long &out) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
        if (token.size() == 1) {
            return false;
        }
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    out = negative ? -value : value;
    return true;
}

bool parseRanged(const std::string &token, int low, int high, int &out) {
    long long value = 0;
    if (!parseIntStrict(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
