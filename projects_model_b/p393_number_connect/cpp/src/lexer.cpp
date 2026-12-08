#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static bool digit_span(const string& token, size_t start) {
    if (start >= token.size()) {
        return false;
    }
    if (token.size() - start > 18) {
        return false;
    }
    for (size_t i = start; i < token.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    return true;
}

vector<string> split_line(const string& raw) {
    vector<string> tokens;
    istringstream stream(raw);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_i64(const string& token, i64& out) {
    size_t start = 0;
    if (!token.empty() && (token[0] == '+' || token[0] == '-')) {
        start = 1;
    }
    if (!digit_span(token, start)) {
        return false;
    }
    out = strtoll(token.c_str(), nullptr, 10);
    return true;
}

bool in_bounds(i64 value, ArgKind kind) {
    switch (kind) {
        case ArgKind::Cap: return value >= 1 && value <= 4096;
        case ArgKind::Id: return value >= 1 && value <= 9999;
        case ArgKind::Num: return value >= 1 && value <= 999;
        case ArgKind::Pos: return value >= -500 && value <= 500;
        case ArgKind::Undo: return value >= 1 && value <= 64;
        case ArgKind::K: return value >= 1 && value <= 64;
        case ArgKind::MinLen: return value >= 1 && value <= 64;
    }
    return false;
}

bool decode_args(const vector<string>& tokens, const vector<ArgKind>& kinds,
                 vector<i64>& out) {
    out.clear();
    for (size_t index = 0; index < kinds.size(); ++index) {
        if (index + 1 >= tokens.size()) {
            return false;
        }
        i64 value = 0;
        if (!parse_i64(tokens[index + 1], value)) {
            return false;
        }
        if (!in_bounds(value, kinds[index])) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool arity_ok(const vector<string>& tokens, size_t count) {
    return tokens.size() == count;
}

string command_of(const vector<string>& tokens) {
    if (tokens.empty()) {
        return "";
    }
    string word = tokens[0];
    for (char& ch : word) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return word;
}

}  // namespace engine
