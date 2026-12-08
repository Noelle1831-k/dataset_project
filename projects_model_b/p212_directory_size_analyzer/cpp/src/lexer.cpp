#include "common.hpp"

#include <cctype>
#include <climits>

using namespace std;

namespace engine {

namespace {

[[noreturn]] void lex_fail(Status code, const string &detail) {
    throw CliError{code, detail};
}

bool ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

}  // namespace

const char *status_text(Status code) {
    switch (code) {
    case Status::Syntax:
        return "SYNTAX";
    case Status::BadArg:
        return "BAD_ARG";
    case Status::Range:
        return "RANGE";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Existing:
        return "EXISTS";
    case Status::Empty:
        return "EMPTY";
    case Status::Limit:
        return "LIMIT";
    case Status::ArgRequired:
        return "ARG_REQUIRED";
    case Status::DupKey:
        return "DUP_KEY";
    default:
        return "INTERNAL";
    }
}

void lex_tokenize(const string &line, string &cmd, vector<string> &tokens) {
    vector<string> parts;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) != 0) {
            ++index;
        }
        size_t start = index;
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) == 0) {
            ++index;
        }
        if (index > start) {
            parts.push_back(line.substr(start, index - start));
        }
    }
    if (parts.empty()) {
        lex_fail(Status::Syntax, "blank command");
    }
    cmd = parts.front();
    for (char &ch : cmd) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    tokens.assign(parts.begin() + 1, parts.end());
}

map<string, string> lex_pairs(const vector<string> &tokens, const vector<string> &allowed) {
    map<string, string> pairs;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            lex_fail(Status::Syntax, "expected key=value");
        }
        string key = token.substr(0, at);
        string raw = token.substr(at + 1);
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            lex_fail(Status::Syntax, "unknown key " + key);
        }
        if (pairs.count(key) != 0) {
            lex_fail(Status::DupKey, "repeated key " + key);
        }
        pairs[key] = raw;
    }
    return pairs;
}

i64 lex_int(const string &raw, const string &name, i64 low, i64 high) {
    size_t index = 0;
    bool negative = false;
    if (raw.empty()) {
        lex_fail(Status::BadArg, name + " must be an integer");
    }
    if (raw[0] == '-' || raw[0] == '+') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (index >= raw.size()) {
        lex_fail(Status::BadArg, name + " must be an integer");
    }
    i64 value = 0;
    bool overflow = false;
    for (; index < raw.size(); ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            lex_fail(Status::BadArg, name + " must be an integer");
        }
        i64 digit = static_cast<i64>(ch - '0');
        if (value > (LLONG_MAX - digit) / 10) {
            overflow = true;
        } else {
            value = value * 10 + digit;
        }
    }
    if (negative) {
        value = -value;
    }
    if (overflow || value < low || value > high) {
        lex_fail(Status::Range, name + " out of range");
    }
    return value;
}

string lex_id(const string &raw) {
    if (raw.size() < 1 || raw.size() > 32) {
        lex_fail(Status::BadArg, "id value");
    }
    for (char ch : raw) {
        if (!ascii_alnum(ch) && ch != '_' && ch != '-') {
            lex_fail(Status::BadArg, "id value");
        }
    }
    return raw;
}

string lex_path(const string &raw) {
    if (raw.size() < 1 || raw.size() > 96 || raw[0] != '/') {
        lex_fail(Status::BadArg, "path value");
    }
    for (char ch : raw) {
        if (ch < 33 || ch > 126) {
            lex_fail(Status::BadArg, "path value");
        }
    }
    return raw;
}

string lex_tier(const string &raw) {
    if (raw.size() < 1 || raw.size() > 16) {
        lex_fail(Status::BadArg, "tier value");
    }
    for (char ch : raw) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            lex_fail(Status::BadArg, "tier value");
        }
    }
    return raw;
}

string lex_status(const string &raw) {
    if (raw != STATUS_ACTIVE && raw != STATUS_ARCHIVED) {
        lex_fail(Status::BadArg, "status value");
    }
    return raw;
}

string lex_choice(const string &raw, const string &name, const vector<string> &choices) {
    if (find(choices.begin(), choices.end(), raw) == choices.end()) {
        lex_fail(Status::BadArg, name + " value");
    }
    return raw;
}

}  // namespace engine
