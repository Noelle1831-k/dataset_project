#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::status_text(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Exists: return "EXISTS";
    case Status::Full: return "FULL";
    default: return "OK";
    }
}

bool engine::has_key(const unordered_map<string, string> &args, const string &key) {
    return args.find(key) != args.end();
}

ParsedLine engine::parse_line(const string &line) {
    istringstream stream(line);
    string command;
    if (!(stream >> command)) {
        throw CommandError(Status::Syntax);
    }
    for (char ch : command) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            throw CommandError(Status::Syntax);
        }
    }
    if (command.empty() || !isalpha(static_cast<unsigned char>(command[0]))) {
        throw CommandError(Status::Syntax);
    }
    ParsedLine parsed;
    parsed.command = command;
    for (char &ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    string token;
    while (stream >> token) {
        size_t equals = token.find('=');
        if (equals == string::npos) {
            throw CommandError(Status::Syntax);
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || value.empty() || !isalpha(static_cast<unsigned char>(key[0]))) {
            throw CommandError(Status::Syntax);
        }
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch)) &&
                !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
                throw CommandError(Status::Syntax);
            }
        }
        if (parsed.args.find(key) != parsed.args.end()) {
            throw CommandError(Status::BadArg);
        }
        parsed.args.emplace(key, value);
    }
    return parsed;
}

i64 engine::parse_int(const unordered_map<string, string> &args, const string &key,
                      i64 fallback, i64 low, i64 high) {
    if (!has_key(args, key)) {
        return fallback;
    }
    string raw = args.at(key);
    size_t first = 0;
    while (first + 1 < raw.size() && raw[first] == '0') {
        first += 1;
    }
    raw = raw.substr(first);
    if (raw.empty() || raw.size() > 9) {
        throw CommandError(Status::BadArg);
    }
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw CommandError(Status::BadArg);
        }
    }
    i64 value = stoll(raw);
    if (value < low || value > high) {
        throw CommandError(Status::BadArg);
    }
    return value;
}

void engine::require_keys(const unordered_map<string, string> &args,
                          const vector<string> &required,
                          const vector<string> &optional) {
    for (const auto &entry : args) {
        bool allowed = false;
        for (const string &key : required) {
            if (entry.first == key) {
                allowed = true;
            }
        }
        for (const string &key : optional) {
            if (entry.first == key) {
                allowed = true;
            }
        }
        if (!allowed) {
            throw CommandError(Status::BadArg);
        }
    }
    for (const string &key : required) {
        if (!has_key(args, key)) {
            throw CommandError(Status::BadArg);
        }
    }
}

string engine::token_text(const string &value, int low, int high) {
    if (static_cast<int>(value.size()) < low ||
        static_cast<int>(value.size()) > high) {
        throw CommandError(Status::BadArg);
    }
    for (char ch : value) {
        if (ch < 33 || ch > 126) {
            throw CommandError(Status::BadArg);
        }
    }
    return value;
}
