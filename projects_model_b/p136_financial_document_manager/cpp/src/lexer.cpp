#include "common.hpp"
#include <cctype>

namespace engine {
using namespace std;

vector<string> lex_tokenize(const string &line) {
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

optional<i64> lex_uint(const string &token, i64 limit) {
    if (token.empty() || token.size() > 14) {
        return nullopt;
    }
    i64 value = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return nullopt;
        }
        value = value * 10 + (ch - '0');
    }
    if (value > limit) {
        return nullopt;
    }
    return value;
}

bool lex_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
              ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool lex_category(const string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (char ch : token) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9'))) {
            return false;
        }
    }
    return true;
}

optional<i64> lex_amount(const string &token) { return lex_uint(token, kMaxAmount); }
optional<i64> lex_retention(const string &token) { return lex_uint(token, kMaxRetention); }

optional<i64> lex_security(const string &token) {
    auto value = lex_uint(token, kMaxSecurity);
    return value && *value >= 1 ? value : nullopt;
}

optional<i64> lex_steps(const string &token) {
    auto value = lex_uint(token, 1000);
    return value && *value >= 1 ? value : nullopt;
}

optional<i64> lex_day(const string &token) { return lex_uint(token, kMaxRetention); }

optional<i64> lex_topk(const string &token) {
    auto value = lex_uint(token, 10);
    return value && *value >= 1 ? value : nullopt;
}

optional<i64> lex_limit(const string &token) { return lex_uint(token, 100); }
}
