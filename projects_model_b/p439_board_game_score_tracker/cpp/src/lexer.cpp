#include "common.hpp"

using namespace std;

namespace engine {

vector<string> lex_line(const string& line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) != 0) {
            ++index;
        }
        size_t start = index;
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) == 0) {
            ++index;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

void expect_arity(const vector<string>& tokens, size_t low, size_t high, const string& field) {
    if (tokens.size() < low || tokens.size() > high) {
        throw LexError{"ARG", field, to_string(tokens.size())};
    }
}

bool is_ident(const string& text, size_t max_len) {
    if (text.empty() || text.size() > max_len) {
        return false;
    }
    for (char ch : text) {
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (!digit && !lower && !upper && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

i64 parse_int(const string& text, i64 low, i64 high, const string& field) {
    i64 sign = 1;
    size_t pos = 0;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= text.size()) {
        throw LexError{"ARG", field, text};
    }
    i64 magnitude = 0;
    for (size_t index = pos; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw LexError{"ARG", field, text};
        }
        if (magnitude > 1000000000LL) {
            throw LexError{"RANGE", field, text};
        }
        magnitude = magnitude * 10 + static_cast<i64>(ch - '0');
    }
    i64 value = sign * magnitude;
    if (value < low || value > high) {
        throw LexError{"RANGE", field, text};
    }
    return value;
}

i64 decode_id(const string& text) { return parse_int(text, MIN_ID, MAX_ID, "id"); }

i64 decode_delta(const string& text) { return parse_int(text, -MAX_DELTA, MAX_DELTA, "delta"); }

i64 decode_limit(const string& text, i64 low, i64 high, const string& field) {
    return parse_int(text, low, high, field);
}

string decode_name(const string& text) {
    if (!is_ident(text, 16)) {
        throw LexError{"ARG", "name", text};
    }
    return text;
}

string decode_game(const string& text) {
    if (!is_ident(text, 12)) {
        throw LexError{"ARG", "game", text};
    }
    return text;
}

}  // namespace engine
