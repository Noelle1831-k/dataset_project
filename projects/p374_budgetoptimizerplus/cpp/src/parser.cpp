#include "app.hpp"

using namespace std;

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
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

bool isDigits(const string &text) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parseBounded(const string &text, long long limit, long long &out) {
    if (!isDigits(text) || text.size() > 16) {
        return false;
    }
    long long value = stoll(text);
    if (value < 0 || value > limit) {
        return false;
    }
    out = value;
    return true;
}

bool parseId(const string &text, int &out) {
    long long value = 0;
    if (!parseBounded(text, MAX_ID, value)) {
        return false;
    }
    if (value == 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseMoney(const string &text, long long &out) {
    return parseBounded(text, MAX_MONEY, out);
}

bool parseDay(const string &text, int &out) {
    long long value = 0;
    if (!parseBounded(text, MAX_DAY, value)) {
        return false;
    }
    if (value == 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validCategory(const string &text) {
    if (text.empty() || text.size() > static_cast<size_t>(MAX_CATEGORY)) {
        return false;
    }
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
