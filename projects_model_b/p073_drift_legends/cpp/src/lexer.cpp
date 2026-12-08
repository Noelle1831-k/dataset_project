#include "common.hpp"
using namespace std;
using namespace engine;

InputLine engine::splitLine(const string &line) {
    InputLine parsed;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        if (parsed.blank) {
            parsed.command = token;
            parsed.blank = false;
        } else {
            parsed.tokens.push_back(token);
        }
    }
    for (char &letter : parsed.command) {
        if (letter >= 'a' && letter <= 'z') {
            letter = static_cast<char>(letter - 32);
        }
    }
    return parsed;
}

bool engine::parseFields(const vector<string> &tokens, FieldSet &fields) {
    fields.values.clear();
    for (const string &token : tokens) {
        const size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) {
            return false;
        }
        const string key = token.substr(0, at);
        if (fields.values.count(key) > 0) {
            return false;
        }
        fields.values.emplace(key, token.substr(at + 1));
    }
    return true;
}

bool engine::exactFields(const FieldSet &fields, const vector<string> &wanted) {
    if (fields.values.size() != wanted.size()) {
        return false;
    }
    for (const string &key : wanted) {
        if (fields.values.count(key) == 0) {
            return false;
        }
    }
    return true;
}

bool engine::parseIntStrict(const string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty()) {
        return false;
    }
    i64 value = 0;
    for (char digit : raw) {
        if (digit < '0' || digit > '9') {
            return false;
        }
        const i64 number = digit - '0';
        if (value > (high - number) / 10) {
            return false;
        }
        value = value * 10 + number;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::parseWord(const string &raw, string &out, size_t limit) {
    if (raw.empty() || raw.size() > limit) {
        return false;
    }
    for (char letter : raw) {
        const bool upper = letter >= 'A' && letter <= 'Z';
        const bool lower = letter >= 'a' && letter <= 'z';
        const bool digit = letter >= '0' && letter <= '9';
        if (!upper && !lower && !digit && letter != '_') {
            return false;
        }
    }
    out = raw;
    return true;
}
