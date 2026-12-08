#include "common.hpp"
#include <sstream>
#include <cctype>

namespace engine {
using namespace std;

Parsed lex_parse_line(const string &line) {
    Parsed parsed;
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty() || tokens.size() > 5) {
        parsed.code = "SYNTAX";
        return parsed;
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        if (tokens[i].size() > 24) {
            parsed.code = "SYNTAX";
            return parsed;
        }
    }
    parsed.ok = true;
    parsed.cmd = tokens[0];
    transform(parsed.cmd.begin(), parsed.cmd.end(), parsed.cmd.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    parsed.args.assign(tokens.begin() + 1, tokens.end());
    return parsed;
}

bool lex_parse_i64(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty() || text.size() > 18) return false;
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') return false;
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) return false;
    out = value;
    return true;
}

bool lex_valid_id(const string &text) {
    if (text.empty() || text.size() > 12) return false;
    for (char ch : text) {
        bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= 'a' && ch <= 'z');
        if (!alnum && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool lex_valid_sku(const string &text) {
    if (text.empty() || text.size() > 10) return false;
    for (char ch : text) {
        bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= 'a' && ch <= 'z');
        if (!alnum && ch != '_' && ch != '-') return false;
    }
    return true;
}
} // namespace engine
