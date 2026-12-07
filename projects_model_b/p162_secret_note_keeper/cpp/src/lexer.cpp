#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {
int command_arity(const string &command) {
    if (command == "ADD") return 5;
    if (command == "EDIT") return 4;
    if (command == "DELETE") return 1;
    if (command == "UNDO") return 1;
    if (command == "FIND") return 4;
    if (command == "SHOW") return 1;
    if (command == "REPORT") return 2;
    return -1;
}
}  // namespace

namespace engine {
namespace lexer {

bool tokenize(const string &line, vector<string> &tokens, string &error) {
    tokens.clear();
    istringstream stream(line);
    string token;
    while (stream >> token) {
        if (token.size() > MAX_TOKEN) {
            error = "token too long";
            return false;
        }
        tokens.push_back(token);
    }
    if (tokens.size() > MAX_TOKENS) {
        error = "too many tokens";
        return false;
    }
    return true;
}

bool decode_int(const string &token, i64 &value) {
    if (token.empty()) return false;
    size_t pos = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        pos = 1;
    }
    if (pos >= token.size()) return false;
    i64 magnitude = 0;
    while (pos < token.size()) {
        const char ch = token[pos];
        if (ch < '0' || ch > '9') return false;
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483647LL) return false;
        ++pos;
    }
    value = negative ? -magnitude : magnitude;
    return true;
}

bool token_ok(const string &token, size_t limit) {
    if (token.empty() || token.size() > limit) return false;
    for (const char ch : token) {
        const unsigned char code = static_cast<unsigned char>(ch);
        if (code < 32 || code > 126) return false;
    }
    return true;
}

bool is_stop_word(const string &word) {
    return word == "EXIT" || word == "QUIT";
}

bool parse_command(const string &line, Parsed &parsed, bool &blank,
                   string &error) {
    vector<string> tokens;
    blank = false;
    if (!tokenize(line, tokens, error)) return false;
    if (tokens.empty()) {
        blank = true;
        return false;
    }
    const int arity = command_arity(tokens[0]);
    if (arity < 0) {
        error = "unknown command";
        return false;
    }
    if (static_cast<int>(tokens.size() - 1) != arity) {
        error = "wrong arity";
        return false;
    }
    parsed.command = tokens[0];
    parsed.args.assign(tokens.begin() + 1, tokens.end());
    return true;
}

}  // namespace lexer
}  // namespace engine
