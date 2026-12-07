#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
const char *code_text(Err code) {
    switch (code) {
    case Err::Syntax: return "SYNTAX";
    case Err::BadKey: return "BAD_KEY";
    case Err::DupKey: return "DUP_KEY";
    case Err::Missing: return "MISSING";
    case Err::TooMany: return "TOO_MANY";
    case Err::BadArg: return "BAD_ARG";
    case Err::Range: return "RANGE";
    case Err::Dup: return "DUP";
    case Err::NotFound: return "NOT_FOUND";
    case Err::NotEligible: return "NOT_ELIGIBLE";
    case Err::NoExercises: return "NO_EXERCISES";
    case Err::NoHistory: return "NO_HISTORY";
    case Err::UnknownCmd: return "UNKNOWN_CMD";
    }
    return "BAD_ARG";
}

Line lex_line(const string &text) {
    Line line;
    istringstream stream(text);
    string raw;
    vector<string> parts;
    while (stream >> raw) parts.push_back(raw);
    if (parts.empty()) return line;
    if (static_cast<int>(parts.size()) > MAX_TOKENS + 1) throw CliError(Err::TooMany);
    line.command = parts[0];
    for (size_t i = 1; i < parts.size(); ++i) {
        const string &item = parts[i];
        size_t at = item.find('=');
        if (at == string::npos || item.find('=', at + 1) != string::npos) throw CliError(Err::Syntax);
        Token token;
        token.key = item.substr(0, at);
        token.value = item.substr(at + 1);
        if (token.key.empty()) throw CliError(Err::BadKey);
        for (char ch : token.key) {
            unsigned char byte = static_cast<unsigned char>(ch);
            if (!isalpha(byte) || !islower(byte)) throw CliError(Err::BadKey);
        }
        if (token.value.empty()) throw CliError(Err::Syntax);
        for (const Token &existing : line.tokens) {
            if (existing.key == token.key) throw CliError(Err::DupKey);
        }
        line.tokens.push_back(token);
    }
    return line;
}

const string *lookup(const Line &line, const string &key) {
    for (const Token &token : line.tokens) {
        if (token.key == key) return &token.value;
    }
    return nullptr;
}

void require_keys(const Line &line, const vector<string> &needed, const vector<string> &optional) {
    for (const Token &token : line.tokens) {
        bool allowed = false;
        for (const string &key : needed) if (key == token.key) allowed = true;
        for (const string &key : optional) if (key == token.key) allowed = true;
        if (!allowed) throw CliError(Err::BadKey);
    }
    for (const string &key : needed) {
        if (lookup(line, key) == nullptr) throw CliError(Err::Missing);
    }
}

i64 parse_int(const Line &line, const string &key, i64 low, i64 high) {
    const string *raw = lookup(line, key);
    if (raw == nullptr || raw->empty() || raw->size() > 9) throw CliError(Err::BadArg);
    for (char ch : *raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw CliError(Err::BadArg);
    }
    i64 value = stoll(*raw);
    if (value < low || value > high) throw CliError(Err::Range);
    return value;
}

string parse_id(const Line &line, const string &key) {
    const string *raw = lookup(line, key);
    if (raw == nullptr || raw->empty() || raw->size() > 12) throw CliError(Err::BadArg);
    for (char ch : *raw) {
        if (!isalnum(static_cast<unsigned char>(ch))) throw CliError(Err::BadArg);
    }
    return *raw;
}
}
