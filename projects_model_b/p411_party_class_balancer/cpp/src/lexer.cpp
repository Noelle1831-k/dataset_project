#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::lex {

Lines split_line(const string &raw) {
    Lines tokens;
    istringstream stream(raw);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (char ch : token) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!(isalnum(byte) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool decode_int(const string &token, i64 low, i64 high, i64 &out) {
    if (token.empty() || token.size() > 11) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        start = 1;
    } else if (token[0] == '+') {
        return false;
    }
    if (start >= token.size() || token.size() - start > 10) {
        return false;
    }
    i64 value = 0;
    for (size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

string command_of(const Lines &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return command;
}

bool token_count(const Lines &tokens, size_t expected) {
    return tokens.size() == expected;
}

string lower_word(const string &value) {
    string result = value;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

} // namespace engine::lex
