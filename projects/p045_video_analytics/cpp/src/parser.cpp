#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

bool is_blank_line(const std::string &line) {
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r') {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    long long sign = 1;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483648LL) {
            return false;
        }
        i += 1;
    }
    value = value * sign;
    if (value < -2147483648LL || value > 2147483647LL) {
        return false;
    }
    out = value;
    return true;
}

bool parse_range(const std::string &tok, long long lo, long long hi, long long &out) {
    long long value = 0;
    if (!parse_int(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool valid_name(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

std::string parse_kind(const std::string &tok) {
    if (tok == "SECURITY" || tok == "RETAIL" || tok == "SPORTS") {
        return tok;
    }
    return "";
}

std::string parse_scope(const std::string &tok) {
    if (tok == "ALL") {
        return "ALL";
    }
    if (valid_name(tok)) {
        return tok;
    }
    return "";
}
