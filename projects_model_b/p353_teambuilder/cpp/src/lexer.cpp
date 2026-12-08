#include "common.hpp"

using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Conflict: return "CONFLICT";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Budget: return "BUDGET";
        case Status::Empty: return "EMPTY";
        default: return "OK";
    }
}

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

Lexed engine::lex_line(const string& line) {
    Lexed result;
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) {
        ++first;
    }
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) {
        --last;
    }
    if (first == last) {
        return result;
    }
    vector<string> parts;
    size_t cursor = first;
    while (cursor < last) {
        while (cursor < last && isspace(static_cast<unsigned char>(line[cursor]))) {
            ++cursor;
        }
        size_t begin = cursor;
        while (cursor < last && !isspace(static_cast<unsigned char>(line[cursor]))) {
            ++cursor;
        }
        if (begin < cursor) {
            parts.push_back(line.substr(begin, cursor - begin));
        }
    }
    for (char ch : parts[0]) {
        if (!ascii_alpha(ch)) {
            throw EngineError(Status::Syntax);
        }
    }
    result.verb = parts[0];
    for (char& ch : result.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t split = parts[index].find('=');
        if (split == string::npos || split == 0 || split + 1 == parts[index].size()) {
            throw EngineError(Status::Syntax);
        }
        string key = parts[index].substr(0, split);
        string value = parts[index].substr(split + 1);
        if (!ascii_alpha(key[0]) || key[0] < 'a' || key[0] > 'z') {
            throw EngineError(Status::Syntax);
        }
        for (char ch : key) {
            if (!(ascii_alpha(ch) || ascii_digit(ch) || ch == '_') || (ch >= 'A' && ch <= 'Z')) {
                throw EngineError(Status::Syntax);
            }
        }
        if (result.args.count(key) != 0) {
            throw EngineError(Status::Syntax);
        }
        result.args[key] = value;
    }
    return result;
}

i64 engine::parse_integer(const string& text) {
    if (text.empty() || text.size() > 18) {
        throw EngineError(Status::BadArg);
    }
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    if (start == text.size()) {
        throw EngineError(Status::BadArg);
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        if (!ascii_digit(text[index])) {
            throw EngineError(Status::BadArg);
        }
        value = value * 10 + (text[index] - '0');
    }
    return negative ? -value : value;
}

i64 engine::decode_int(const map<string, string>& args, const string& key,
                       bool required, i64 fallback, i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            throw EngineError(Status::BadArg);
        }
        return fallback;
    }
    i64 value = parse_integer(found->second);
    if (value < low || value > high) {
        throw EngineError(Status::BadArg);
    }
    return value;
}

string engine::decode_choice(const map<string, string>& args, const string& key,
                             const vector<string>& choices, bool required,
                             const string& fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            throw EngineError(Status::BadArg);
        }
        return fallback;
    }
    if (find(choices.begin(), choices.end(), found->second) == choices.end()) {
        throw EngineError(Status::BadArg);
    }
    return found->second;
}

string engine::decode_ident(const map<string, string>& args, const string& key,
                            bool required, const string& fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            throw EngineError(Status::BadArg);
        }
        return fallback;
    }
    const string& value = found->second;
    if (value.empty() || value.size() > 24) {
        throw EngineError(Status::BadArg);
    }
    for (char ch : value) {
        if (!(ascii_alpha(ch) || ascii_digit(ch) || ch == '_' || ch == '-')) {
            throw EngineError(Status::BadArg);
        }
    }
    return value;
}

void engine::ensure_keys(const map<string, string>& args,
                         const vector<string>& allowed) {
    for (const auto& entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw EngineError(Status::Syntax);
        }
    }
}
