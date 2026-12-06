#include "app.hpp"

bool parse_id(const std::string &tok, std::string &out) {
    if (tok.empty() || (int)tok.size() > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parse_name(const std::string &tok, int limit, std::string &out) {
    if (tok.empty() || (int)tok.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        int code = (int)tok[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parse_category(const std::string &tok, bool allow_star, std::string &out) {
    if (allow_star && tok == "*") {
        out = "*";
        return true;
    }
    return parse_name(tok, MAX_CAT_LEN, out);
}

bool parse_int(const std::string &tok, long long low, long long high,
               long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = (tok[0] == '-') ? 1 : 0;
    if (start == tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); ++i) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long value = std::atoll(tok.c_str());
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

int days_in_month(int year, int month) {
    if (month == 2) {
        bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return leap ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

bool parse_date(const std::string &tok, long long &out) {
    if (tok.size() != 8) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    int year = std::atoi(tok.substr(0, 4).c_str());
    int month = std::atoi(tok.substr(4, 2).c_str());
    int day = std::atoi(tok.substr(6, 2).c_str());
    if (year < 1970 || year > 2100 || month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > days_in_month(year, month)) {
        return false;
    }
    out = std::atoll(tok.c_str());
    return true;
}

bool parse_amount(const std::string &tok, bool allow_zero, long long &out) {
    long long low = allow_zero ? 0 : 1;
    return parse_int(tok, low, MAX_AMOUNT, out);
}

std::string format_date(long long value) {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%04lld%02lld%02lld",
                  value / 10000, (value / 100) % 100, value % 100);
    return std::string(buf);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace((unsigned char)line[i])) {
            ++i;
        }
        size_t start = i;
        while (i < line.size() && !std::isspace((unsigned char)line[i])) {
            ++i;
        }
        if (i > start) {
            out.push_back(line.substr(start, i - start));
        }
    }
    return out;
}
