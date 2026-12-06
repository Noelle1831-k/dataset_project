#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string word;
    while (stream >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

bool parse_int(const std::string &token, int low, int high, int &out) {
    std::size_t start = 0;
    long long sign = 1;
    if (token.empty()) {
        return false;
    }
    if (token[0] == '+') {
        start = 1;
    } else if (token[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
    }
    long long signed_value = sign * value;
    if (signed_value < static_cast<long long>(low) ||
        signed_value > static_cast<long long>(high)) {
        return false;
    }
    out = static_cast<int>(signed_value);
    return true;
}

std::string parse_id(const std::string &token) {
    if (token.empty() || token.size() > 24) {
        return "";
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        bool punct = ch == '_' || ch == '.' || ch == ':' || ch == '-';
        if (!alpha && !digit && !punct) {
            return "";
        }
    }
    return token;
}

std::string parse_name(const std::string &token) {
    if (token.empty() || token.size() > 40) {
        return "";
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        unsigned char code = static_cast<unsigned char>(token[i]);
        if (code < 33 || code > 126) {
            return "";
        }
    }
    return token;
}

std::string parse_class(const std::string &token) {
    if (class_weight(token) > 0) {
        return token;
    }
    return "";
}

bool parse_flags(const std::string &token, int &out) {
    return parse_int(token, 0, 15, out);
}

int class_weight(const std::string &cls) {
    if (cls == "clean") {
        return 10;
    }
    if (cls == "pup") {
        return 30;
    }
    if (cls == "suspicious") {
        return 45;
    }
    if (cls == "malware") {
        return 80;
    }
    if (cls == "ransomware") {
        return 95;
    }
    return 0;
}

std::vector<std::string> error_line(const std::string &code) {
    std::vector<std::string> lines;
    lines.push_back("ERR " + code);
    return lines;
}

bool arity(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}
