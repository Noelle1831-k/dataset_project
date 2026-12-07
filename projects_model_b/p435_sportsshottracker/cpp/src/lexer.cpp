#include "common.hpp"

namespace engine {
using namespace std;

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

}  // namespace

Status tokenize(const string &line, string &command, Args &args) {
    args.clear();
    command.clear();
    size_t pos = 0;
    const size_t len = line.size();
    while (pos < len && is_space(line[pos])) {
        ++pos;
    }
    if (pos >= len) {
        return Status::BadSyntax;
    }
    size_t start = pos;
    while (pos < len && !is_space(line[pos])) {
        ++pos;
    }
    command = line.substr(start, pos - start);
    if (command.find('=') != string::npos) {
        return Status::BadSyntax;
    }
    for (size_t idx = 0; idx < command.size(); ++idx) {
        if (command[idx] < 'A' || command[idx] > 'Z') {
            return Status::BadSyntax;
        }
    }
    while (true) {
        while (pos < len && is_space(line[pos])) {
            ++pos;
        }
        if (pos >= len) {
            break;
        }
        start = pos;
        while (pos < len && !is_space(line[pos])) {
            ++pos;
        }
        const string token = line.substr(start, pos - start);
        const size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 >= token.size()) {
            return Status::BadSyntax;
        }
        const string key = token.substr(0, eq);
        const string value = token.substr(eq + 1);
        if (args.find(key) != args.end()) {
            return Status::BadSyntax;
        }
        args[key] = value;
    }
    return Status::Ok;
}

Status decode_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return Status::BadArg;
    }
    for (size_t idx = 0; idx < text.size(); ++idx) {
        if (text[idx] < '0' || text[idx] > '9') {
            return Status::BadArg;
        }
    }
    if (text.size() > 12) {
        return Status::Range;
    }
    i64 value = 0;
    for (size_t idx = 0; idx < text.size(); ++idx) {
        value = value * 10 + (text[idx] - '0');
    }
    if (value < low || value > high) {
        return Status::Range;
    }
    out = value;
    return Status::Ok;
}

Status decode_id(const string &text, string &out) {
    if (text.empty() || text.size() > 24) {
        return Status::BadArg;
    }
    for (size_t idx = 0; idx < text.size(); ++idx) {
        const char ch = text[idx];
        const bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '.' && ch != '-') {
            return Status::BadArg;
        }
    }
    out = text;
    return Status::Ok;
}

Status decode_choice(const string &text, const vector<string> &allowed, string &out) {
    for (size_t idx = 0; idx < allowed.size(); ++idx) {
        if (allowed[idx] == text) {
            out = text;
            return Status::Ok;
        }
    }
    return Status::BadArg;
}

Status check_keys(const Args &args, const vector<string> &allowed) {
    for (Args::const_iterator it = args.begin(); it != args.end(); ++it) {
        if (find(allowed.begin(), allowed.end(), it->first) == allowed.end()) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

Status fetch(const Args &args, const string &key, string &out) {
    Args::const_iterator it = args.find(key);
    if (it == args.end()) {
        return Status::BadArg;
    }
    out = it->second;
    return Status::Ok;
}

const char *status_code(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadSyntax: return "BAD_SYNTAX";
        case Status::BadArg: return "BAD_ARG";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
        case Status::DupId: return "DUP_ID";
        case Status::DupShot: return "DUP_SHOT";
        case Status::NoAthlete: return "NO_ATHLETE";
        case Status::NoShot: return "NO_SHOT";
        case Status::Range: return "RANGE";
        case Status::RollbackEmpty: return "ROLLBACK_EMPTY";
        case Status::RollbackRange: return "ROLLBACK_RANGE";
    }
    return "BAD_ARG";
}

}  // namespace engine
