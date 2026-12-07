#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

int parseInteger(const string &token, long long &value) {
    if (token.empty()) {
        return 0;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start == token.size()) {
        return 0;
    }
    long long magnitude = 0;
    for (size_t index = start; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (magnitude <= 1000000000LL) {
            magnitude = magnitude * 10 + (ch - '0');
        }
    }
    value = negative ? -magnitude : magnitude;
    return 1;
}

bool inIntegerRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool splitCommand(const string &line, string &command, vector<string> &args) {
    string current;
    vector<string> parts;
    for (size_t index = 0; index <= line.size(); ++index) {
        char ch = index < line.size() ? line[index] : ' ';
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (parts.empty()) {
        return false;
    }
    command = parts[0];
    args.assign(parts.begin() + 1, parts.end());
    return true;
}

bool parseIntegers(const vector<string> &tokens, vector<long long> &values) {
    values.clear();
    for (const string &token : tokens) {
        long long value = 0;
        if (!parseInteger(token, value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}
