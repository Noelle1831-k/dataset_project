#include "app.hpp"

using namespace std;

bool isSpaceChar(char value) {
    return value == ' ' || value == '\t' || value == '\r' || value == '\n' || value == '\f' || value == '\v';
}

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    size_t start = 0;
    while (start < line.size() && isSpaceChar(line[start])) {
        start += 1;
    }
    size_t end = line.size();
    while (end > start && isSpaceChar(line[end - 1])) {
        end -= 1;
    }
    size_t index = start;
    while (index < end) {
        if (isSpaceChar(line[index])) {
            index += 1;
            continue;
        }
        size_t begin = index;
        while (index < end && !isSpaceChar(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(begin, index - begin));
    }
    return tokens;
}

bool parseInteger(const string &text, long long low, long long high, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    long long sign = 1;
    if (text[0] == '-' || text[0] == '+') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long value = 0;
    while (index < text.size()) {
        char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        value = value * 10 + (digit - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool validName(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (char value : token) {
        bool letter = (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z');
        bool digit = value >= '0' && value <= '9';
        if (!letter && !digit && value != '.' && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

bool validKind(const string &token) {
    return token == "FILE" || token == "APP";
}

bool validCode(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char value : token) {
        bool upper = value >= 'A' && value <= 'Z';
        bool digit = value >= '0' && value <= '9';
        if (!upper && !digit && value != '_') {
            return false;
        }
    }
    return true;
}
