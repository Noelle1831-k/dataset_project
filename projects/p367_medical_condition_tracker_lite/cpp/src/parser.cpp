#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::string cur;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

bool isToken(const std::string &text) {
    if (text.empty() || static_cast<int>(text.size()) > NAME_LIMIT) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseStrictInt(const std::string &text, int lo, int hi, int &out) {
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
    if (body.empty() || static_cast<int>(body.size()) > 12) {
        return false;
    }
    long long digits = 0;
    for (size_t i = 0; i < body.size(); ++i) {
        char ch = body[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        digits = digits * 10 + (ch - '0');
    }
    long long value = static_cast<long long>(sign) * digits;
    if (value < lo || value > hi) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parsePositive(const std::string &text, int &out) {
    return parseStrictInt(text, 1, 1000000000, out);
}

std::string parseFilter(const std::string &text, bool &valid) {
    std::string upper;
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
        upper.push_back(ch);
    }
    if (upper == "ACTIVE" || upper == "RESOLVED" || upper == "ALL") {
        valid = true;
        return upper;
    }
    valid = false;
    return std::string();
}

Result makeErr(const std::string &code) {
    Result res;
    res.ok = false;
    res.lines.push_back("ERR " + code);
    return res;
}

Result makeOk(const std::vector<std::string> &lines) {
    Result res;
    res.ok = true;
    res.lines = lines;
    return res;
}
