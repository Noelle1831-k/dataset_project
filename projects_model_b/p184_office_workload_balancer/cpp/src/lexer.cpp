#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::error_code(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::Arg: return "ARG";
    case Status::Range: return "RANGE";
    case Status::Duplicate: return "DUPLICATE";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Overload: return "OVERLOAD";
    case Status::Empty: return "EMPTY";
    default: return "OK";
    }
}

bool engine::has_key(const map<string, string> &args, const string &key) {
    return args.find(key) != args.end();
}

Status engine::reject_extra(const map<string, string> &args, initializer_list<const char *> allowed) {
    set<string> accepted;
    for (const char *key : allowed) accepted.insert(key);
    for (const auto &entry : args) {
        if (accepted.find(entry.first) == accepted.end()) return Status::Syntax;
    }
    return Status::Ok;
}

Status engine::parse_line(const string &line, string &command, map<string, string> &args) {
    istringstream stream(line);
    string part;
    args.clear();
    if (!(stream >> part)) return Status::Syntax;
    command.clear();
    for (char ch : part) command.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    while (stream >> part) {
        const size_t equals = part.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= part.size()) return Status::Syntax;
        string key = part.substr(0, equals);
        string value = part.substr(equals + 1);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key.empty() || value.empty() || args.find(key) != args.end()) return Status::Syntax;
        args[key] = value;
    }
    return Status::Ok;
}

Status engine::parse_int(const string &raw, i64 low, i64 high, i64 &value) {
    if (raw.empty()) return Status::Arg;
    const size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start >= raw.size()) return Status::Arg;
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) return Status::Arg;
    }
    try {
        value = stoll(raw);
    } catch (const exception &) {
        return Status::Arg;
    }
    if (value < low) return Status::Range;
    if (value > high) return Status::Range;
    return Status::Ok;
}

Status engine::parse_id(const string &raw, string &value) {
    if (raw.size() < 1 || raw.size() > 31 || raw[0] == '-') return Status::Arg;
    for (char ch : raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '-' && ch != '_') return Status::Arg;
    }
    value = raw;
    return Status::Ok;
}

Status engine::parse_name(const string &raw, string &value) {
    if (raw.empty() || raw.size() > 40) return Status::Arg;
    for (char ch : raw) {
        if (isspace(static_cast<unsigned char>(ch))) return Status::Arg;
    }
    value = raw;
    return Status::Ok;
}

Status engine::parse_status(const string &raw, string &value) {
    value.clear();
    for (char ch : raw) value.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    if (value != "OPEN" && value != "DONE") return Status::Arg;
    return Status::Ok;
}
