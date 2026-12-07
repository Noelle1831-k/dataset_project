#include "common.hpp"

using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Rollback: return "ROLLBACK";
        case Status::Empty: return "EMPTY";
        default: return "OK";
    }
}

Parsed engine::parse_fields(const string &line) {
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        throw Error{Status::Syntax, "empty"};
    }
    Parsed parsed;
    parsed.command = token;
    for (char &ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    while (stream >> token) {
        if (count(token.begin(), token.end(), '=') != 1) {
            throw Error{Status::Syntax, "token=" + token};
        }
        size_t split = token.find('=');
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (key.empty() || value.empty()) {
            throw Error{Status::Syntax, "token=" + token};
        }
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (parsed.fields.count(key) != 0) {
            throw Error{Status::Syntax, "duplicate=" + key};
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

i64 engine::parse_int(const string &text, i64 low, i64 high, const string &key) {
    if (text.empty()) {
        throw Error{Status::BadArg, key + "=" + text};
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start >= text.size()) {
        throw Error{Status::BadArg, key + "=" + text};
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            throw Error{Status::BadArg, key + "=" + text};
        }
    }
    long long value = stoll(text);
    if (value < low || value > high) {
        throw Error{Status::Range, key + "=" + text};
    }
    return static_cast<i64>(value);
}

bool engine::valid_ident(const string &text, size_t maximum) {
    if (text.empty() || text.size() > maximum) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string engine::ident(const string &text, const string &key, size_t maximum) {
    if (!valid_ident(text, maximum)) {
        throw Error{Status::BadArg, key + "=" + text};
    }
    return text;
}

void engine::require_fields(const Fields &fields, initializer_list<const char *> names) {
    for (const char *name : names) {
        if (fields.count(name) == 0) {
            throw Error{Status::BadArg, string("missing=") + name};
        }
    }
}

void engine::reject_unknown(const Fields &fields, initializer_list<const char *> allowed) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw Error{Status::Syntax, "key=" + entry.first};
        }
    }
}
