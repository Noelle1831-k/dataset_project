#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t pos = 0; pos < line.size(); pos += 1) {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

string normalize_command(const string &token) {
    string upper;
    for (size_t pos = 0; pos < token.size(); pos += 1) {
        char ch = token[pos];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
        upper.push_back(ch);
    }
    return upper;
}

bool is_name(const string &text) {
    int length = static_cast<int>(text.size());
    if (length == 0 || length > NAME_LIMIT) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') || first == '_')) {
        return false;
    }
    for (int pos = 0; pos < length; pos += 1) {
        char ch = text[pos];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool scan_integer(const string &text, long long limit, long long &out) {
    int length = static_cast<int>(text.size());
    if (length == 0 || length > 8) {
        return false;
    }
    int pos = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos == length) {
        return false;
    }
    long long value = 0;
    while (pos < length) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > limit) {
            return false;
        }
        pos += 1;
    }
    out = negative ? -value : value;
    return true;
}

bool parse_index(const string &text, int &out) {
    long long value = 0;
    if (!scan_integer(text, IDX_LIMIT - 1, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_value(const string &text, int &out) {
    long long value = 0;
    if (!scan_integer(text, VAL_LIMIT, value)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_positive(const string &text, int maximum, int &out) {
    long long value = 0;
    if (!scan_integer(text, maximum, value)) {
        return false;
    }
    if (value <= 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
