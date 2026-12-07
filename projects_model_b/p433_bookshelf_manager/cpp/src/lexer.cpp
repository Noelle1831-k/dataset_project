#include "common.hpp"
using namespace std;
using namespace engine;

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool engine::lex_valid_word(const string &value, size_t limit) {
    if (value.empty() || value.size() > limit) {
        return false;
    }
    for (char ch : value) {
        if (!ascii_alpha(ch) && !ascii_digit(ch) && ch != '.' && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

NumResult engine::lex_parse_int(const string &value, i64 low, i64 high) {
    NumResult result;
    if (value.empty()) {
        result.error = "ERR ARG";
        return result;
    }
    size_t pos = 0;
    bool negative = value[0] == '-';
    if (negative) {
        pos = 1;
    }
    if (pos == value.size()) {
        result.error = "ERR ARG";
        return result;
    }
    unsigned long long magnitude = 0;
    for (; pos < value.size(); ++pos) {
        char ch = value[pos];
        if (!ascii_digit(ch)) {
            result.error = "ERR ARG";
            return result;
        }
        magnitude = magnitude * 10 + static_cast<unsigned long long>(ch - '0');
        if (magnitude > 100000000000000000ULL) {
            result.error = "ERR RANGE";
            return result;
        }
    }
    i64 number = static_cast<i64>(magnitude);
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        result.error = "ERR RANGE";
        return result;
    }
    result.ok = true;
    result.value = number;
    return result;
}

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Decoded engine::lex_parse_kv(const vector<string> &tokens,
                             const vector<string> &allowed) {
    Decoded decoded;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == token.size() ||
            token.find('=', equals + 1) != string::npos) {
            decoded.error = "ERR SYNTAX";
            return decoded;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        bool key_shape = !key.empty() && key[0] >= 'a' && key[0] <= 'z';
        for (char ch : key) {
            if (!((ch >= 'a' && ch <= 'z') || ascii_digit(ch) || ch == '_')) {
                key_shape = false;
            }
        }
        if (!key_shape || value.empty()) {
            decoded.error = "ERR SYNTAX";
            return decoded;
        }
        if (!allowed.empty() && find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            decoded.error = "ERR ARG";
            return decoded;
        }
        if (decoded.fields.count(key) != 0) {
            decoded.error = "ERR SYNTAX";
            return decoded;
        }
        decoded.fields[key] = value;
    }
    decoded.ok = true;
    return decoded;
}
