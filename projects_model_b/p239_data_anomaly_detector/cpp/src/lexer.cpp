#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_text(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Limit: return "LIMIT";
        default: return "SYNTAX";
    }
}

Lexed engine::split_line(const string &line) {
    istringstream input(line);
    Lexed result;
    if (!(input >> result.command) || result.command.size() > 16) throw LexError{Status::Syntax};
    for (char &ch : result.command) ch = static_cast<char>(toupper(ch));
    string token;
    while (input >> token) result.tokens.push_back(token);
    return result;
}

Pairs engine::parse_pairs(const vector<string> &tokens) {
    Pairs pairs;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) throw LexError{Status::Syntax};
        string key = token.substr(0, at);
        if (pairs.values.count(key)) throw LexError{Status::Syntax};
        pairs.values[key] = token.substr(at + 1);
    }
    return pairs;
}

i64 engine::decode_int(const string &raw, i64 low, i64 high) {
    if (raw.empty() || raw.size() > 12) throw LexError{Status::BadArg};
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start == raw.size()) throw LexError{Status::BadArg};
    for (size_t i = start; i < raw.size(); ++i) if (!isdigit(static_cast<unsigned char>(raw[i]))) throw LexError{Status::BadArg};
    string body = raw.substr(start);
    if (body.size() > 1 && body[0] == '0') throw LexError{Status::BadArg};
    i64 value = stoll(raw);
    if (value < low || value > high) throw LexError{Status::BadArg};
    return value;
}

string engine::decode_id(const string &raw) {
    if (raw.empty() || raw.size() > 24) throw LexError{Status::BadArg};
    for (char ch : raw) if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') throw LexError{Status::BadArg};
    return raw;
}

string engine::decode_name(const string &raw) {
    if (raw.empty() || raw.size() > 32) throw LexError{Status::BadArg};
    for (char ch : raw) if (!isalnum(static_cast<unsigned char>(ch)) && !strchr("_-./:", ch)) throw LexError{Status::BadArg};
    return raw;
}

void engine::require_keys(const Pairs &pairs, initializer_list<const char *> required) {
    if (pairs.values.size() != required.size()) throw LexError{Status::BadArg};
    for (const char *key : required) if (!pairs.values.count(key)) throw LexError{Status::BadArg};
}

void engine::allow_keys(const Pairs &pairs, initializer_list<const char *> required,
                        initializer_list<const char *> optional) {
    for (const char *key : required) if (!pairs.values.count(key)) throw LexError{Status::BadArg};
    for (const auto &item : pairs.values) {
        bool found = false;
        for (const char *key : required) found = found || item.first == key;
        for (const char *key : optional) found = found || item.first == key;
        if (!found) throw LexError{Status::BadArg};
    }
}
