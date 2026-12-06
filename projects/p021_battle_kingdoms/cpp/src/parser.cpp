#include "app.hpp"

namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r') {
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

bool parse_int(const std::string &text, ll *out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    ll value = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483648LL) {
            return false;
        }
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < -2147483648LL || value > 2147483647LL) {
        return false;
    }
    *out = value;
    return true;
}

std::string parse_enum(const std::string &text, const std::vector<std::string> &allowed) {
    std::string upper = text;
    for (char &ch : upper) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    for (const std::string &name : allowed) {
        if (name == upper) {
            return name;
        }
    }
    return std::string();
}

bool valid_name(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

}  // namespace parser
