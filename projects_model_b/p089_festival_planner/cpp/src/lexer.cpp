#include "common.hpp"

using namespace std;
using namespace engine;

bool ParsedLine::has(const string &key) const {
    return args.find(key) != args.end();
}

string ParsedLine::get(const string &key) const {
    auto found = args.find(key);
    return found == args.end() ? string() : found->second;
}

const char *engine::status_code(Status code) {
    switch (code) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        case Status::Command: return "COMMAND";
        case Status::State: return "STATE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Rollback: return "ROLLBACK";
        case Status::Limit: return "LIMIT";
        default: return "OK";
    }
}

void engine::lex_parse(const string &text, ParsedLine &out) {
    istringstream stream(text);
    string token;
    vector<string> tokens;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        throw Status::Syntax;
    }
    out.command = tokens.front();
    transform(out.command.begin(), out.command.end(), out.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    for (char ch : out.command) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            throw Status::Command;
        }
    }
    out.args.clear();
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string &part = tokens[i];
        size_t equal = part.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == part.size()
            || part.find('=', equal + 1) != string::npos) {
            throw Status::Syntax;
        }
        string key = part.substr(0, equal);
        string value = part.substr(equal + 1);
        if (value.size() > 64 || key.front() < 'a' || key.front() > 'z') {
            throw Status::Syntax;
        }
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch))
                && ch != '_') {
                throw Status::Syntax;
            }
        }
        if (!out.args.emplace(key, value).second) {
            throw Status::Syntax;
        }
    }
}

i64 engine::lex_int(const ParsedLine &line, const string &key, i64 low, i64 high) {
    if (!line.has(key)) {
        throw Status::BadArg;
    }
    string raw = line.get(key);
    size_t index = 0;
    bool negative = false;
    if (raw[index] == '+' || raw[index] == '-') {
        negative = raw[index] == '-';
        ++index;
    }
    if (index == raw.size()) {
        throw Status::BadArg;
    }
    i64 value = 0;
    for (; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            throw Status::BadArg;
        }
        if (value > 1000000000000000LL) {
            throw Status::BadArg;
        }
        value = value * 10 + (raw[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Status::BadArg;
    }
    return value;
}

void engine::lex_require(const ParsedLine &line, const vector<string> &keys) {
    for (const auto &key : keys) {
        if (!line.has(key)) {
            throw Status::BadArg;
        }
    }
}

void engine::lex_reject(const ParsedLine &line, const vector<string> &allowed) {
    for (const auto &entry : line.args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw Status::BadArg;
        }
    }
}
