#include "common.hpp"

using namespace std;

namespace engine {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        size_t start = i;
        while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

string parse_verb(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw ProtocolError{"ARG_COUNT"};
    }
    string verb;
    for (char ch : tokens[0]) {
        verb.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    const char *known[] = {"REGISTER", "UPDATE", "REMOVE", "BUDGET", "ROLLBACK",
                           "REPORT", "LEADERBOARD", "EXIT", "QUIT"};
    for (const char *item : known) {
        if (verb == item) {
            return verb;
        }
    }
    throw ProtocolError{"UNKNOWN_CMD"};
}

i64 decode_int(const string &text, i64 low, i64 high, const string &code) {
    if (text.size() > 12) {
        throw ProtocolError{code};
    }
    size_t start = 0;
    bool negative = false;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        throw ProtocolError{code};
    }
    i64 value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            throw ProtocolError{code};
        }
        value = value * 10 + static_cast<i64>(text[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ProtocolError{code};
    }
    return value;
}

string decode_category(const string &text) {
    if (text.empty() || text.size() > 16) {
        throw ProtocolError{"BAD_CATEGORY"};
    }
    if (text[0] < 'a' || text[0] > 'z') {
        throw ProtocolError{"BAD_CATEGORY"};
    }
    for (size_t i = 1; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            throw ProtocolError{"BAD_CATEGORY"};
        }
    }
    return text;
}

void decode_pair(const string &token, string &key, string &value) {
    size_t at = token.find('=');
    if (at == string::npos || at == 0) {
        throw ProtocolError{"ARG_SHAPE"};
    }
    key = token.substr(0, at);
    value = token.substr(at + 1);
}

void expect_arity(const vector<string> &tokens, size_t count) {
    if (tokens.size() != count) {
        throw ProtocolError{"ARG_COUNT"};
    }
}

}  // namespace engine
