#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) ++i;
        size_t start = i;
        while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) ++i;
        if (start < i) tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool engine::lex_valid_id(const string &value) {
    if (value.empty() || value.size() > 16) return false;
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::lex_parse_int(const string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) return false;
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '+' || token[pos] == '-') {
        negative = token[pos] == '-';
        ++pos;
    }
    if (pos == token.size()) return false;
    i64 magnitude = 0;
    for (; pos < token.size(); ++pos) {
        if (!isdigit(static_cast<unsigned char>(token[pos]))) return false;
        int digit = token[pos] - '0';
        if (magnitude > (LLONG_MAX - digit) / 10) return false;
        magnitude = magnitude * 10 + digit;
    }
    i64 candidate = negative ? -magnitude : magnitude;
    if (candidate < low || candidate > high) return false;
    value = candidate;
    return true;
}

bool engine::lex_field(const string &token, string &key, string &value) {
    size_t at = token.find('=');
    if (at == string::npos || at == 0 || at + 1 == token.size()) return false;
    key = token.substr(0, at);
    value = token.substr(at + 1);
    transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return true;
}
