#include "common.hpp"
#include <algorithm>
#include <cctype>
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string part;
    while (stream >> part) {
        tokens.push_back(part);
    }
    if (!tokens.empty()) {
        for (char &ch : tokens[0]) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
    }
    return tokens;
}

bool engine::decodeInt(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos == text.size()) {
        return false;
    }
    i64 parsed = 0;
    for (; pos < text.size(); pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
    }
    parsed *= sign;
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool engine::validId(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string engine::decodeEnum(const string &text, const vector<string> &choices) {
    string value = text;
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (find(choices.begin(), choices.end(), value) == choices.end()) {
        return "";
    }
    return value;
}
