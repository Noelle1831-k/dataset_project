#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

namespace {
const size_t MAX_TOKENS = 12;
const size_t MAX_TOKEN_LENGTH = 32;
}

string engine::uppercase(string text) {
    for (char& value : text) {
        value = static_cast<char>(toupper(static_cast<unsigned char>(value)));
    }
    return text;
}

bool engine::tokenize(const string& line, vector<string>& tokens) {
    tokens.clear();
    string token;
    for (char value : line) {
        if (isspace(static_cast<unsigned char>(value))) {
            if (!token.empty()) {
                if (token.size() > MAX_TOKEN_LENGTH || tokens.size() >= MAX_TOKENS) {
                    tokens.clear();
                    return false;
                }
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(value);
        }
    }
    if (!token.empty()) {
        if (token.size() > MAX_TOKEN_LENGTH || tokens.size() >= MAX_TOKENS) {
            tokens.clear();
            return false;
        }
        tokens.push_back(token);
    }
    return true;
}

bool engine::parse_integer(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) {
        return false;
    }
    i64 value = 0;
    for (char digit : text) {
        if (digit < '0' || digit > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(digit - '0');
        if (value > high) {
            return false;
        }
    }
    if (value < low) {
        return false;
    }
    out = value;
    return true;
}

bool engine::parse_id(const string& text, string& out) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char value : text) {
        const bool alpha = (value >= 'A' && value <= 'Z') ||
                           (value >= 'a' && value <= 'z');
        const bool digit = value >= '0' && value <= '9';
        if (!alpha && !digit && value != '_') {
            return false;
        }
    }
    out = uppercase(text);
    return true;
}

bool engine::parse_choice(const string& text, const vector<string>& allowed,
                          string& out) {
    const string value = uppercase(text);
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        return false;
    }
    out = value;
    return true;
}
