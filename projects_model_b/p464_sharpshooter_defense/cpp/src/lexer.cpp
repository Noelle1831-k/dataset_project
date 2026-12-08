#include "common.hpp"

using namespace std;
using namespace engine;

static bool asciiAlphaNum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9');
}

vector<string> engine::splitTokens(const string& line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool engine::parseInteger(const string& text, i64 low, i64 high, i64& value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (index == text.size()) {
        return false;
    }
    i64 parsed = 0;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    i64 signedValue = negative ? -parsed : parsed;
    if (signedValue < low || signedValue > high) {
        return false;
    }
    value = signedValue;
    return true;
}

bool engine::parseId(const string& text, string& value) {
    if (text.empty() || text.size() > 32 || !asciiAlphaNum(text[0])) {
        return false;
    }
    for (size_t index = 1; index < text.size(); index += 1) {
        char ch = text[index];
        if (!asciiAlphaNum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    value = text;
    return true;
}

bool engine::parseRifle(const string& text, string& value) {
    if (text != "M24" && text != "AWM" && text != "BARRETT") {
        return false;
    }
    value = text;
    return true;
}
