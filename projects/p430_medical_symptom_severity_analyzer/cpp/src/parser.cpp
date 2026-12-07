#include "app.hpp"

using namespace std;

bool parse_integer(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long total = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(total * sign);
    return true;
}

bool is_sym(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t index = 1; index < text.size(); index += 1) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_day(int value) {
    return value >= 1 && value <= 10000;
}

bool valid_severity(int value) {
    return value >= 0 && value <= 10;
}

bool valid_duration(int value) {
    return value >= 0 && value <= 1440;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}
