#include "app.hpp"

#include <cctype>

namespace app {

Tokens tokenize(const std::string& line) {
    Tokens parts;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) != 0) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) == 0) {
            pos += 1;
        }
        parts.push_back(line.substr(start, pos - start));
    }
    return parts;
}

bool parse_int(const std::string& tok, int lo, int hi, int& out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t idx = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    if (idx >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        idx += 1;
    }
    value *= sign;
    if (value < lo || value > hi) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_emp(const std::string& tok) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

int parse_kind(const std::string& tok) {
    if (tok == "ANNUAL") {
        return KIND_ANNUAL;
    }
    if (tok == "SICK") {
        return KIND_SICK;
    }
    if (tok == "UNPAID") {
        return KIND_UNPAID;
    }
    return -1;
}

int parse_status(const std::string& tok) {
    if (tok == "PENDING") {
        return ST_PENDING;
    }
    if (tok == "APPROVED") {
        return ST_APPROVED;
    }
    if (tok == "REJECTED") {
        return ST_REJECTED;
    }
    return -1;
}

int parse_filter(const std::string& tok, bool kind_domain, bool& ok) {
    ok = true;
    if (tok == "ALL" || tok == "ANY" || tok == "*") {
        return -1;
    }
    if (kind_domain) {
        int kind = parse_kind(tok);
        if (kind >= 0) {
            return kind;
        }
    } else {
        int status = parse_status(tok);
        if (status >= 0) {
            return status;
        }
    }
    ok = false;
    return -1;
}

const char* kind_name(int kind) {
    if (kind == KIND_ANNUAL) {
        return "ANNUAL";
    }
    if (kind == KIND_SICK) {
        return "SICK";
    }
    return "UNPAID";
}

const char* status_name(int status) {
    if (status == ST_PENDING) {
        return "PENDING";
    }
    if (status == ST_APPROVED) {
        return "APPROVED";
    }
    return "REJECTED";
}

}  // namespace app
