#include "common.hpp"
using namespace std;
using namespace engine;

bool Args::has(const string& key) const {
    for (const auto& entry : entries) {
        if (entry.first == key) return true;
    }
    return false;
}

const string* Args::get(const string& key) const {
    for (const auto& entry : entries) {
        if (entry.first == key) return &entry.second;
    }
    return nullptr;
}

Status engine::lex_parse(const string& line, string& command, Args& args) {
    istringstream stream(line);
    string token;
    if (!(stream >> token)) return Status::Syntax;
    command.clear();
    for (char ch : token) {
        if (!isalpha(static_cast<unsigned char>(ch))) return Status::Syntax;
        command.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    args.entries.clear();
    while (stream >> token) {
        const size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size()) return Status::Syntax;
        if (token.find('=', equal + 1) != string::npos) return Status::Syntax;
        const string key = token.substr(0, equal);
        const string value = token.substr(equal + 1);
        if (args.has(key)) return Status::Syntax;
        args.entries.push_back(make_pair(key, value));
    }
    return Status::Ok;
}

bool engine::lex_unknown(const Args& args, initializer_list<const char*> allowed) {
    for (const auto& entry : args.entries) {
        bool found = false;
        for (const char* key : allowed) {
            if (entry.first == key) { found = true; break; }
        }
        if (!found) return true;
    }
    return false;
}

Status engine::lex_int(const Args& args, const string& key, i64 low, i64 high,
                       bool required, i64 fallback, i64& out) {
    const string* raw = args.get(key);
    if (raw == nullptr) {
        if (required) return Status::BadArg;
        out = fallback;
        return Status::Ok;
    }
    if (raw->size() > 12) return Status::Range;
    size_t start = 0;
    if ((*raw)[0] == '-') {
        start = 1;
        if (raw->size() == 1) return Status::Type;
    }
    for (size_t i = start; i < raw->size(); ++i) {
        if (!isdigit(static_cast<unsigned char>((*raw)[i]))) return Status::Type;
    }
    try {
        out = stoll(*raw);
    } catch (...) {
        return Status::Range;
    }
    if (out < low || out > high) return Status::Range;
    return Status::Ok;
}

Status engine::lex_text(const Args& args, const string& key, size_t limit,
                        bool required, const string& fallback, string& out) {
    const string* raw = args.get(key);
    if (raw == nullptr) {
        if (required) return Status::BadArg;
        out = fallback;
        return Status::Ok;
    }
    if (raw->size() > limit) return Status::Range;
    for (char ch : *raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return Status::Syntax;
    }
    out = *raw;
    return Status::Ok;
}

string engine::lex_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOTFOUND";
        case Status::Empty: return "EMPTY";
        case Status::Dup: return "DUP";
        case Status::Range: return "RANGE";
        case Status::Type: return "TYPE";
        case Status::Syntax: return "SYNTAX";
        case Status::Cmd: return "CMD";
        case Status::State: return "STATE";
        default: return "STATE";
    }
}
