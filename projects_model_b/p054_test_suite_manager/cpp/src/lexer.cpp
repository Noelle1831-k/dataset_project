#include "common.hpp"

using namespace std;

namespace engine {

namespace {

string to_upper(const string &text) {
    string upper = text;
    for (size_t i = 0; i < upper.size(); ++i) {
        char ch = upper[i];
        if (ch >= 'a' && ch <= 'z') {
            upper[i] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return upper;
}

bool is_word_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_';
}

}  // namespace

vector<string> split_words(const string &line) {
    vector<string> words;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                words.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        words.push_back(current);
    }
    return words;
}

bool is_name(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > kNameMax) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (!is_word_char(ch) && ch != '-') {
            return false;
        }
    }
    return true;
}

i64 decode_int(const string &token, i64 low, i64 high) {
    if (token.empty()) {
        throw LexError{"SYNTAX"};
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
    }
    string body = token.substr(start);
    if (body.empty()) {
        throw LexError{"SYNTAX"};
    }
    if (static_cast<int>(body.size()) > kDigitLimit) {
        throw LexError{"RANGE"};
    }
    i64 value = 0;
    for (size_t i = 0; i < body.size(); ++i) {
        char ch = body[i];
        if (ch < '0' || ch > '9') {
            throw LexError{"SYNTAX"};
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw LexError{"RANGE"};
    }
    return value;
}

string decode_choice(const string &token, const vector<string> &allowed) {
    string upper = to_upper(token);
    for (size_t i = 0; i < allowed.size(); ++i) {
        if (allowed[i] == upper) {
            return upper;
        }
    }
    throw LexError{"ARG"};
}

string decode_command(const string &token) {
    string upper = to_upper(token);
    if (upper.empty()) {
        throw LexError{"SYNTAX"};
    }
    for (size_t i = 0; i < upper.size(); ++i) {
        if (!is_word_char(upper[i])) {
            throw LexError{"SYNTAX"};
        }
    }
    return upper;
}

}  // namespace engine
