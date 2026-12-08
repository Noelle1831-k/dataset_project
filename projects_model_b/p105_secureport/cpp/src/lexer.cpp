#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

namespace engine {
namespace lex {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

string normalize(const string &token) {
    string out = token;
    for (char &ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return out;
}

bool parse_int(const string &token, i64 low, i64 high, i64 &out) {
    size_t pos = 0;
    bool negative = false;
    if (pos < token.size() && (token[pos] == '+' || token[pos] == '-')) {
        negative = token[pos] == '-';
        pos += 1;
    }
    if (pos >= token.size()) return false;
    i64 value = 0;
    for (; pos < token.size(); pos += 1) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') return false;
        int digit = ch - '0';
        if (value > (LLONG_MAX - digit) / 10) return false;
        value = value * 10 + digit;
    }
    if (negative) value = -value;
    if (value < low || value > high) return false;
    out = value;
    return true;
}

bool parse_rollback(const vector<string> &tokens, i64 &out) {
    if (tokens.empty()) {
        out = 1;
        return true;
    }
    if (tokens.size() != 1) return false;
    return parse_int(tokens[0], 1, 1000000, out);
}

bool parse_limit(const vector<string> &tokens, i64 &out, bool &has_value) {
    if (tokens.empty()) {
        has_value = false;
        out = 0;
        return true;
    }
    if (tokens.size() != 1) return false;
    has_value = true;
    return parse_int(tokens[0], 0, 1000000, out);
}

}
}
