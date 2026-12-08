#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Pairs engine::parse_pairs(const vector<string> &tokens) {
    Pairs pairs;
    for (const string &token : tokens) {
        const size_t at = token.find('=');
        if (at == string::npos || token.find('=', at + 1) != string::npos
            || at == 0 || at + 1 == token.size()) {
            fail("ERR SYNTAX");
        }
        const string key = token.substr(0, at);
        if (!pairs.count(key)) {
            pairs[key] = token.substr(at + 1);
        } else {
            fail("ERR SYNTAX");
        }
        for (char ch : key) {
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
                fail("ERR SYNTAX");
            }
        }
    }
    return pairs;
}

i64 engine::parse_int(const string &text, i64 low, i64 high) {
    if (text.empty() || text == "+" || text == "-") {
        fail("ERR BAD_ARG");
    }
    bool neg = false;
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        neg = text[0] == '-';
        start = 1;
    }
    if (start == text.size()) {
        fail("ERR BAD_ARG");
    }
    i64 value = 0;
    const char *begin = text.data() + start;
    const char *end = text.data() + text.size();
    auto parsed = from_chars(begin, end, value);
    if (parsed.ec != errc{} || parsed.ptr != end) {
        fail("ERR BAD_ARG");
    }
    if (neg) {
        value = -value;
    }
    if (value < low || value > high) {
        fail("ERR BAD_ARG");
    }
    return value;
}

string engine::parse_token(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        fail("ERR BAD_ARG");
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            fail("ERR BAD_ARG");
        }
    }
    return text;
}

void engine::require_exact(const Pairs &pairs, const vector<string> &keys) {
    for (const string &key : keys) {
        if (!pairs.count(key)) {
            fail("ERR BAD_ARG");
        }
    }
    for (const auto &entry : pairs) {
        if (find(keys.begin(), keys.end(), entry.first) == keys.end()) {
            fail("ERR BAD_FIELD");
        }
    }
}

void engine::optional_keys(const Pairs &pairs, const vector<string> &keys) {
    for (const auto &entry : pairs) {
        if (find(keys.begin(), keys.end(), entry.first) == keys.end()) {
            fail("ERR BAD_FIELD");
        }
    }
}
