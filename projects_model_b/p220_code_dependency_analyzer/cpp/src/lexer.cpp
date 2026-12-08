#include "common.hpp"

using namespace std;

namespace engine {

static bool moduleChar(char c) {
    if (c >= 'A' && c <= 'Z') return true;
    if (c >= 'a' && c <= 'z') return true;
    if (c >= '0' && c <= '9') return true;
    return c == '_' || c == '.' || c == ':' || c == '-';
}

vector<string> splitLine(const string& raw) {
    vector<string> tokens;
    size_t at = 0;
    while (at < raw.size()) {
        while (at < raw.size() && isspace(static_cast<unsigned char>(raw[at]))) at += 1;
        size_t start = at;
        while (at < raw.size() && !isspace(static_cast<unsigned char>(raw[at]))) at += 1;
        if (at > start) tokens.push_back(raw.substr(start, at - start));
    }
    return tokens;
}

string decodeModule(const vector<string>& tokens, size_t index) {
    if (index >= tokens.size()) throw TokenError("BAD_NAME");
    const string& tok = tokens[index];
    if (tok.size() < 1 || tok.size() > 32) throw TokenError("BAD_NAME");
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (!moduleChar(tok[i])) throw TokenError("BAD_NAME");
    }
    return tok;
}

static bool digitRun(const string& tok, size_t from, size_t to) {
    if (to <= from) return false;
    if (to - from > 7) return false;
    for (size_t i = from; i < to; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') return false;
    }
    return true;
}

i64 decodeCount(const vector<string>& tokens, size_t index, i64 lo, i64 hi) {
    if (index >= tokens.size()) throw TokenError("BAD_INT");
    const string& tok = tokens[index];
    if (!digitRun(tok, 0, tok.size())) throw TokenError("BAD_INT");
    i64 value = static_cast<i64>(strtoll(tok.c_str(), nullptr, 10));
    if (value < lo || value > hi) throw TokenError("OUT_OF_RANGE");
    return value;
}

i64 decodeSigned(const vector<string>& tokens, size_t index, i64 lo, i64 hi) {
    if (index >= tokens.size()) throw TokenError("BAD_INT");
    const string& tok = tokens[index];
    size_t from = 0;
    if (!tok.empty() && (tok[0] == '+' || tok[0] == '-')) from = 1;
    if (!digitRun(tok, from, tok.size())) throw TokenError("BAD_INT");
    i64 value = static_cast<i64>(strtoll(tok.c_str(), nullptr, 10));
    if (value < lo || value > hi) throw TokenError("OUT_OF_RANGE");
    return value;
}

i64 decodeOptionalCount(const vector<string>& tokens, size_t index, i64 fallback,
                        i64 lo, i64 hi) {
    if (index >= tokens.size()) return fallback;
    return decodeCount(tokens, index, lo, hi);
}

void expectArity(const vector<string>& tokens, size_t exact) {
    if (tokens.size() != exact) throw TokenError("BAD_ARITY");
}

void expectRangeArity(const vector<string>& tokens, size_t lo, size_t hi) {
    if (tokens.size() < lo || tokens.size() > hi) throw TokenError("BAD_ARITY");
}

string canonicalCommand(const string& token) {
    if (token.empty()) throw TokenError("BAD_CMD");
    for (size_t i = 0; i < token.size(); i += 1) {
        if (!isalpha(static_cast<unsigned char>(token[i]))) throw TokenError("BAD_CMD");
    }
    string upper = token;
    for (size_t i = 0; i < upper.size(); i += 1) {
        upper[i] = static_cast<char>(toupper(static_cast<unsigned char>(upper[i])));
    }
    return upper;
}

vector<string> splitCsv(const string& text) {
    vector<string> parts;
    string current;
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] == ',') {
            if (!current.empty()) parts.push_back(current);
            current.clear();
        } else {
            current.push_back(text[i]);
        }
    }
    if (!current.empty()) parts.push_back(current);
    return parts;
}

}  // namespace engine
