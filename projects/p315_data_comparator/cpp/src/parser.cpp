#include "app.hpp"

Outcome ok_outcome() {
    Outcome out;
    out.ok = true;
    return out;
}

Outcome err_outcome(const string &code) {
    Outcome out;
    out.ok = false;
    out.err = code;
    return out;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool is_name(const string &tok) {
    if (tok.size() == 0 || tok.size() > 24) {
        return false;
    }
    char first = tok[0];
    if (!isalpha((unsigned char)first) && first != '_') {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &tok, long long &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (tok[0] == '-' || tok[0] == '+') {
        negative = tok[0] == '-';
        pos = 1;
    }
    if (pos >= tok.size() || tok.size() - pos > 9) {
        return false;
    }
    long long value = 0;
    for (; pos < tok.size(); pos += 1) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool parse_value(const string &tok, long long &out) {
    long long val = 0;
    if (!parse_int(tok, val)) {
        return false;
    }
    if (val < VALUE_MIN || val > VALUE_MAX) {
        return false;
    }
    out = val;
    return true;
}

bool parse_row_id(const string &tok, long long &out) {
    long long val = 0;
    if (!parse_int(tok, val)) {
        return false;
    }
    if (val < 1 || val > MAX_ROW_ID) {
        return false;
    }
    out = val;
    return true;
}

bool parse_count(const string &tok, long long &out) {
    long long val = 0;
    if (!parse_int(tok, val)) {
        return false;
    }
    if (val < 1 || val > MAX_UNDO) {
        return false;
    }
    out = val;
    return true;
}
