#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool ascii_word(const string& text) {
    if (text.empty()) return false;
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (!lower && !upper) return false;
    }
    return true;
}

bool ascii_key(const string& text) {
    if (text.empty() || !(text[0] >= 'a' && text[0] <= 'z')) return false;
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') return false;
    }
    return true;
}
}  // namespace

string engine::lex_upper(string text) {
    for (char& ch : text) {
        if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
    }
    return text;
}

Command engine::lex_parse(const string& line) {
    Command result;
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        result.status = Status::Empty;
        return result;
    }
    size_t last = line.find_last_not_of(" \t\r\n");
    string trimmed = line.substr(first, last - first + 1);
    istringstream stream(trimmed);
    string token;
    stream >> token;
    if (!ascii_word(token)) {
        result.status = Status::Syntax;
        return result;
    }
    result.name = lex_upper(token);
    while (stream >> token) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos) {
            result.status = Status::Syntax;
            return result;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (!ascii_key(key) || value.empty() || result.params.count(key) != 0) {
            result.status = Status::Syntax;
            return result;
        }
        result.params[key] = value;
    }
    return result;
}

bool engine::lex_parse_int(const string& text, i64& value) {
    if (text.empty()) return false;
    i64 parsed = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') return false;
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000LL) return false;
    }
    value = parsed;
    return true;
}

bool engine::lex_has_keys(const Command& command, const vector<string>& required,
                          const vector<string>& optional) {
    if (command.status != Status::Ok) return false;
    for (const auto& item : command.params) {
        bool allowed = false;
        for (const string& key : required) allowed = allowed || item.first == key;
        for (const string& key : optional) allowed = allowed || item.first == key;
        if (!allowed) return false;
    }
    for (const string& key : required) {
        if (command.params.count(key) == 0) return false;
    }
    return true;
}

const char* engine::lex_error_text(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        case Status::Duplicate: return "DUP_ID";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::Unknown: return "UNKNOWN";
        default: return "UNKNOWN";
    }
}
