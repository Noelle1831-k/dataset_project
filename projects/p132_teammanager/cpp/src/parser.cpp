#include "app.hpp"

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> parts;
    std::string cur;
    std::size_t begin = 0;
    std::size_t end = line.size();
    const char* blanks = " \t\r\n";
    while (begin < end && std::strchr(blanks, line[begin]) != nullptr) {
        begin += 1;
    }
    while (end > begin && std::strchr(blanks, line[end - 1]) != nullptr) {
        end -= 1;
    }
    for (std::size_t i = begin; i < end; i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool parseArg(const std::string& text, int low, int high, int& out) {
    if (text.empty()) {
        return false;
    }
    std::string body = text;
    int sign = 1;
    if (body[0] == '-' || body[0] == '+') {
        if (body[0] == '-') {
            sign = -1;
        }
        body = body.substr(1);
    }
    if (body.empty() || body.size() > 12) {
        return false;
    }
    for (std::size_t i = 0; i < body.size(); i += 1) {
        if (body[i] < '0' || body[i] > '9') {
            return false;
        }
    }
    long long value = std::stoll(body) * static_cast<long long>(sign);
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseRole(const std::string& text, std::string& out) {
    const char* roles[4] = {"gk", "def", "mid", "fwd"};
    for (int i = 0; i < 4; i += 1) {
        if (text == roles[i]) {
            out = roles[i];
            return true;
        }
    }
    return false;
}

bool validId(const std::string& text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool arity(const std::vector<std::string>& tokens, std::size_t count) {
    return tokens.size() == count;
}
