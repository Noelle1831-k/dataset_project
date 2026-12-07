#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    int i = 0;
    int n = static_cast<int>(line.size());
    while (i < n) {
        char c = line[i];
        if (c == ' ' || c == '\t' || c == '\r') {
            i += 1;
            continue;
        }
        int start = i;
        while (i < n && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool is_blank(const std::string &line) {
    return tokenize(line).empty();
}

bool is_comment(const std::string &line) {
    std::vector<std::string> toks = tokenize(line);
    if (toks.empty()) {
        return false;
    }
    return toks[0][0] == '#';
}

static bool id_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return true;
    }
    if (c >= 'A' && c <= 'Z') {
        return true;
    }
    if (c >= '0' && c <= '9') {
        return true;
    }
    return c == '_' || c == '-';
}

std::string parse_id_tok(const std::string &text, std::string &out) {
    if (text.empty() || static_cast<int>(text.size()) > 24) {
        return "ID";
    }
    for (int i = 0; i < static_cast<int>(text.size()); i += 1) {
        if (!id_char(text[i])) {
            return "ID";
        }
    }
    out = text;
    return "";
}

std::string parse_kind_tok(const std::string &text, std::string &out) {
    std::string low = text;
    for (int i = 0; i < static_cast<int>(low.size()); i += 1) {
        if (low[i] >= 'A' && low[i] <= 'Z') {
            low[i] = static_cast<char>(low[i] - 'A' + 'a');
        }
    }
    if (low == "income") {
        out = "income";
        return "";
    }
    if (low == "expense") {
        out = "expense";
        return "";
    }
    return "KIND";
}

static bool scan_digits(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    int start = 0;
    if (text[0] == '+') {
        start = 1;
    }
    if (start >= static_cast<int>(text.size())) {
        return false;
    }
    value = 0;
    for (int i = start; i < static_cast<int>(text.size()); i += 1) {
        char c = text[i];
        if (c < '0' || c > '9') {
            return false;
        }
        value = value * 10 + (c - '0');
        if (value > 1000000000) {
            return false;
        }
    }
    return true;
}

std::string parse_amount_tok(const std::string &text, int &out) {
    long long value = 0;
    if (!scan_digits(text, value)) {
        return "RANGE";
    }
    if (value < MIN_AMOUNT || value > MAX_AMOUNT) {
        return "RANGE";
    }
    out = static_cast<int>(value);
    return "";
}

std::string parse_prio_tok(const std::string &text, int &out) {
    long long value = 0;
    if (!scan_digits(text, value)) {
        return "RANGE";
    }
    if (value < MIN_PRIO || value > MAX_PRIO) {
        return "RANGE";
    }
    out = static_cast<int>(value);
    return "";
}

std::string parse_count_tok(const std::string &text, int upper, int &out) {
    long long value = 0;
    if (text.empty()) {
        return "ARG";
    }
    for (int i = 0; i < static_cast<int>(text.size()); i += 1) {
        char c = text[i];
        if (c < '0' || c > '9') {
            return "ARG";
        }
        value = value * 10 + (c - '0');
        if (value > 1000000000) {
            return "ARG";
        }
    }
    if (value < 1 || value > upper) {
        return "RANGE";
    }
    out = static_cast<int>(value);
    return "";
}

std::string parse_cat_tok(const std::string &text, std::string &out) {
    if (text.empty() || static_cast<int>(text.size()) > 24) {
        return "ID";
    }
    for (int i = 0; i < static_cast<int>(text.size()); i += 1) {
        if (!id_char(text[i])) {
            return "ID";
        }
    }
    out = text;
    return "";
}

std::string parse_selector_tok(const std::string &text, std::string &out) {
    std::string low = text;
    for (int i = 0; i < static_cast<int>(low.size()); i += 1) {
        if (low[i] >= 'A' && low[i] <= 'Z') {
            low[i] = static_cast<char>(low[i] - 'A' + 'a');
        }
    }
    if (low == "all" || low == "*") {
        out = "ALL";
        return "";
    }
    if (low == "income" || low == "expense") {
        out = low;
        return "";
    }
    return "KIND";
}
