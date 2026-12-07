#include "app.hpp"

using namespace std;

bool is_ascii_alnum(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= 'a' && ch <= 'z';
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

bool parse_int(const string &text, long long &out) {
    out = 0;
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
    }
    out = sign * value;
    return true;
}

bool parse_range(const string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_token(const string &text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (is_ascii_alnum(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_track(const string &text, string &out) {
    if (!valid_token(text, 12)) {
        return false;
    }
    out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return true;
}
