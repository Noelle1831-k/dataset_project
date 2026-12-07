#include "app.hpp"

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool is_ident(const std::string &tok) {
    if (tok.empty() || static_cast<int>(tok.size()) > IDENT_MAX) {
        return false;
    }
    std::size_t i = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_int(const std::string &tok, long long &value) {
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
    long long acc = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (acc > 9000000000000000LL) {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        idx += 1;
    }
    value = acc * sign;
    return true;
}

std::string check_ident(const std::string &tok, std::string &value) {
    if (!is_ident(tok)) {
        return "ERR ARG";
    }
    value = tok;
    return "OK";
}

std::string check_amount(const std::string &tok, long long high, long long &value) {
    long long parsed = 0;
    if (!parse_int(tok, parsed)) {
        return "ERR ARG";
    }
    if (parsed < 0 || parsed > high) {
        return "ERR RANGE";
    }
    value = parsed;
    return "OK";
}

std::string check_units(const std::string &tok, int &value) {
    long long parsed = 0;
    if (!parse_int(tok, parsed)) {
        return "ERR ARG";
    }
    if (parsed < 0 || parsed > UNITS_MAX) {
        return "ERR RANGE";
    }
    value = static_cast<int>(parsed);
    return "OK";
}

std::string check_month(const std::string &tok, bool allow_zero, int &value) {
    long long parsed = 0;
    if (!parse_int(tok, parsed)) {
        return "ERR ARG";
    }
    int low = allow_zero ? 0 : MONTH_MIN;
    if (parsed < low || parsed > MONTH_MAX) {
        return "ERR RANGE";
    }
    value = static_cast<int>(parsed);
    return "OK";
}

int arity(const std::vector<std::string> &tokens) {
    return static_cast<int>(tokens.size()) - 1;
}
