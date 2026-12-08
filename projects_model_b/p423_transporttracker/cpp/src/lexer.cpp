#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_word_char(char ch) {
    const bool lower = ch >= 'a' && ch <= 'z';
    const bool upper = ch >= 'A' && ch <= 'Z';
    const bool digit = is_digit(ch);
    return lower || upper || digit || ch == '-' || ch == '_';
}

}  // namespace

vector<string> split_words(const string &line) {
    vector<string> words;
    string token;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!token.empty()) {
                words.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) {
        words.push_back(token);
    }
    return words;
}

i64 parse_int(const string &token, i64 lo, i64 hi) {
    if (token.empty()) {
        throw ProtocolError("ERR BADARG");
    }
    const size_t start = (token[0] == '+' || token[0] == '-') ? 1U : 0U;
    if (start >= token.size()) {
        throw ProtocolError("ERR BADARG");
    }
    if (token.size() - start > 12) {
        throw ProtocolError("ERR BADARG");
    }
    i64 value = 0;
    for (size_t i = start; i < token.size(); ++i) {
        if (!is_digit(token[i])) {
            throw ProtocolError("ERR BADARG");
        }
        value = value * 10 + static_cast<i64>(token[i] - '0');
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < lo || value > hi) {
        throw ProtocolError("ERR BADARG");
    }
    return value;
}

string parse_word(const string &token, size_t lo_len, size_t hi_len) {
    if (token.size() < lo_len || token.size() > hi_len) {
        throw ProtocolError("ERR BADARG");
    }
    for (char ch : token) {
        if (!is_word_char(ch)) {
            throw ProtocolError("ERR BADARG");
        }
    }
    return token;
}

map<string, string> parse_pairs(const vector<string> &tokens,
                                const vector<string> &allowed,
                                size_t min_count, size_t max_count) {
    if (tokens.size() < min_count || tokens.size() > max_count) {
        throw ProtocolError("ERR SYNTAX");
    }
    map<string, string> out;
    for (const string &token : tokens) {
        const size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || token.find('=', eq + 1) != string::npos) {
            throw ProtocolError("ERR SYNTAX");
        }
        const string key = token.substr(0, eq);
        const string value = token.substr(eq + 1);
        if (value.empty()) {
            throw ProtocolError("ERR SYNTAX");
        }
        bool known = false;
        for (const string &candidate : allowed) {
            if (candidate == key) {
                known = true;
                break;
            }
        }
        if (!known || out.count(key) > 0) {
            throw ProtocolError("ERR SYNTAX");
        }
        out[key] = value;
    }
    return out;
}

}  // namespace engine
