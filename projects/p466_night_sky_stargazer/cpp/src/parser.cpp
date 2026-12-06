#include "app.hpp"

#include <cctype>

using namespace std;

const long long PARSE_LIMIT = 1000000000000000LL;

vector<string> tokenize(const string &line) {
    vector<string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

bool validToken(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

bool parseIntStrict(const string &text, long long &out) {
    if (text.empty() || text == "-") {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (text[0] == '-') {
        start = 1;
        sign = -1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    while (start < text.size()) {
        char ch = text[start];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > (PARSE_LIMIT - (ch - '0')) / 10) {
            return false;
        }
        value = value * 10 + (ch - '0');
        start += 1;
    }
    out = sign * value;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
