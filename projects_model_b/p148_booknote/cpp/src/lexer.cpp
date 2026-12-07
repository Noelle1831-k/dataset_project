#include "common.hpp"

namespace engine {
using namespace std;

void check(Status status) {
    if (status != Status::Ok) throw status;
}

bool has_arg(const map<string, string>& args, const string& key) {
    return args.find(key) != args.end();
}

void reject_unknown(const map<string, string>& args, initializer_list<string> allowed) {
    for (const auto& item : args) {
        bool known = false;
        for (const string& key : allowed) known = known || item.first == key;
        if (!known) throw Status::Arg;
    }
}

string ascii_lower(string value) {
    for (char& ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return value;
}

string ascii_upper(string value) {
    for (char& ch : value) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return value;
}

string status_text(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::UnknownCommand: return "UNKNOWN_COMMAND";
        case Status::Arg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Exists: return "EXISTS";
        case Status::NotFound: return "NOT_FOUND";
        case Status::NoBook: return "NO_BOOK";
        case Status::HasNotes: return "HAS_NOTES";
        case Status::EmptyJournal: return "EMPTY_JOURNAL";
        default: return "SYNTAX";
    }
}

ParsedLine lex_parse(const string& line) {
    ParsedLine result;
    string text = line;
    size_t first = text.find_first_not_of(" \t\r\n\v\f");
    if (first == string::npos || text[first] == '#') {
        result.blank = true;
        return result;
    }
    size_t last = text.find_last_not_of(" \t\r\n\v\f");
    text = text.substr(first, last - first + 1);
    if (text.size() > 1600) {
        result.status = Status::Syntax;
        return result;
    }
    istringstream stream(text);
    string part;
    stream >> part;
    result.command = ascii_upper(part);
    while (stream >> part) {
        size_t at = part.find('=');
        if (at == string::npos || part.find('=', at + 1) != string::npos) {
            result.status = Status::Syntax;
            return result;
        }
        string key = ascii_lower(part.substr(0, at));
        string value = part.substr(at + 1);
        if (key.empty() || value.empty() || result.args.count(key)) {
            result.status = Status::Syntax;
            return result;
        }
        result.args[key] = value;
    }
    if (result.args.size() > 10) result.status = Status::Arg;
    return result;
}

Status lex_int(const string& value, i64& out) {
    if (value.empty()) return Status::Arg;
    size_t start = value[0] == '-' ? 1 : 0;
    if (start >= value.size()) return Status::Arg;
    if (value.size() - start > 1 && value[start] == '0') return Status::Arg;
    for (size_t i = start; i < value.size(); ++i) {
        if (value[i] < '0' || value[i] > '9') return Status::Arg;
    }
    i64 number = 0;
    for (size_t i = start; i < value.size(); ++i) {
        number = number * 10 + (value[i] - '0');
        if (number > 1000000000000LL) return Status::Range;
    }
    out = start == 1 ? -number : number;
    return Status::Ok;
}

Status lex_require(const map<string, string>& args, const string& key, string& out) {
    auto found = args.find(key);
    if (found == args.end()) return Status::Arg;
    out = found->second;
    return Status::Ok;
}

Status lex_id(const string& value, char prefix, string& out) {
    if (value.empty() || value.size() > 24 || value[0] != prefix) return Status::Arg;
    string tail = ascii_upper(value.substr(1));
    if (tail.empty()) return Status::Arg;
    for (char ch : tail) {
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= '0' && ch <= '9') && ch != '_' && ch != '-') {
            return Status::Arg;
        }
    }
    out = ascii_upper(value);
    return Status::Ok;
}

Status lex_word(const map<string, string>& args, const string& key, string& out, size_t limit) {
    auto found = args.find(key);
    if (found == args.end()) return Status::Arg;
    if (found->second.empty() || found->second.size() > limit) return Status::Arg;
    for (char ch : found->second) {
        if (isspace(static_cast<unsigned char>(ch))) return Status::Arg;
    }
    out = found->second;
    return Status::Ok;
}

Status lex_word_default(const map<string, string>& args, const string& key,
                        const string& fallback, string& out, size_t limit) {
    if (!has_arg(args, key)) {
        out = fallback;
        return Status::Ok;
    }
    return lex_word(args, key, out, limit);
}

Status lex_within(i64 value, i64 low, i64 high) {
    return value < low || value > high ? Status::Range : Status::Ok;
}
}
