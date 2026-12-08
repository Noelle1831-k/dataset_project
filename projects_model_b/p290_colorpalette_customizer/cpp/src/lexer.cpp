#include "common.hpp"

namespace engine {
using namespace std;

Lexed lex_line(const string &line) {
    if (line.size() > 1024) {
        throw Fault{"RANGE"};
    }
    istringstream stream(line);
    string command;
    if (!(stream >> command)) {
        return {"", {}};
    }
    vector<Token> tokens;
    string word;
    while (stream >> word) {
        const size_t at = word.find('=');
        if (at == string::npos || at == 0 || at + 1 >= word.size()) {
            throw Fault{"SYNTAX"};
        }
        if (word.find('=', at + 1) != string::npos) {
            throw Fault{"SYNTAX"};
        }
        tokens.push_back({word.substr(0, at), word.substr(at + 1)});
    }
    return {command, tokens};
}

i64 lex_int(const string &text) {
    if (text.empty() || (text.size() == 1 && text[0] == '-')) {
        throw Fault{"BAD_ARG"};
    }
    const size_t start = text[0] == '-' ? 1 : 0;
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            throw Fault{"BAD_ARG"};
        }
    }
    errno = 0;
    const long long value = strtoll(text.c_str(), nullptr, 10);
    if (errno == ERANGE) {
        throw Fault{"RANGE"};
    }
    return static_cast<i64>(value);
}

i64 lex_range(const string &text, i64 low, i64 high) {
    const i64 value = lex_int(text);
    if (value < low || value > high) {
        throw Fault{"RANGE"};
    }
    return value;
}

map<string, string> lex_args(const vector<Token> &tokens,
                             const vector<string> &allowed) {
    map<string, string> args;
    for (const Token &token : tokens) {
        if (find(allowed.begin(), allowed.end(), token.key) == allowed.end() ||
            args.count(token.key) != 0) {
            throw Fault{"SYNTAX"};
        }
        args[token.key] = token.value;
    }
    return args;
}

void lex_require(const map<string, string> &args, const vector<string> &keys) {
    for (const string &key : keys) {
        if (args.count(key) == 0) {
            throw Fault{"SYNTAX"};
        }
    }
}

}  // namespace engine
