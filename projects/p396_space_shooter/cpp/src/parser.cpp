#include "app.hpp"

using namespace std;

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parse_int(const string &tok, int &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-' || tok[0] == '+') {
        negative = tok[0] == '-';
        start = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value <= 1000000000LL) {
            value = value * 10 + (long long)(ch - '0');
        }
    }
    long long signed_value = negative ? -value : value;
    if (signed_value > 1000000000LL) {
        signed_value = 1000000001LL;
    }
    if (signed_value < -1000000000LL) {
        signed_value = -1000000001LL;
    }
    out = (int)signed_value;
    return true;
}

bool in_range(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool valid_id(const string &tok) {
    if (tok.size() < 1 || tok.size() > 16) {
        return false;
    }
    size_t i = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !letter && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

int kind_index(const string &tok) {
    for (int i = 0; i < 3; i += 1) {
        if (tok == KIND_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

int module_index(const string &tok) {
    for (int i = 0; i < 3; i += 1) {
        if (tok == MODULE_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

string err(const string &code) {
    return "ERR " + code;
}
