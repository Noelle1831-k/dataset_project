#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (isspace(static_cast<unsigned char>(ch))) {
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

bool isAsciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isIdChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (isAsciiDigit(ch)) {
        return true;
    }
    return ch == '_';
}

bool validId(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (!isIdChar(text[i])) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    size_t length = text.size() - start;
    if (length == 0 || length > 16) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        if (!isAsciiDigit(text[i])) {
            return false;
        }
        value = value * 10 + static_cast<long long>(text[i] - '0');
    }
    if (value > MAX_MAGNITUDE) {
        return false;
    }
    out = negative ? -value : value;
    return true;
}

bool parseNonNegative(const string &text, long long &out) {
    long long value = 0;
    if (!parseInteger(text, value) || value < 0) {
        return false;
    }
    out = value;
    return true;
}

bool parsePositive(const string &text, long long &out) {
    long long value = 0;
    if (!parseInteger(text, value) || value <= 0) {
        return false;
    }
    out = value;
    return true;
}

bool validCategory(const string &text) {
    if (text == "product" || text == "service") {
        return true;
    }
    if (text == "subscription" || text == "other") {
        return true;
    }
    return false;
}

string commandOf(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(toupper(static_cast<unsigned char>(command[i])));
    }
    return command;
}
