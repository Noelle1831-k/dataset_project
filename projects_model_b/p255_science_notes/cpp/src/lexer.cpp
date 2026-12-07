#include "common.hpp"
using namespace std;
using namespace engine;

string engine::code_name(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "BAD_ARG";
        case Status::Range: return "RANGE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE";
        default: return "INTERNAL";
    }
}

Parsed engine::tokenize(const std::string& line) {
    istringstream input(line);
    vector<string> parts;
    string part;
    while (input >> part) parts.push_back(part);
    if (parts.empty()) return {"", {}, false};
    const string& command = parts[0];
    if (command == "EXIT" || command == "QUIT" || command == "EOF") {
        if (parts.size() != 1) throw Fault{Status::BadArg};
        return {command, {}, true};
    }
    if (command != "CREATE" && command != "NOTE" && command != "UPDATE" &&
        command != "REMOVE" && command != "ROLLBACK" && command != "QUERY") {
        throw Fault{Status::Syntax};
    }
    Args args;
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& item = parts[i];
        size_t equals = item.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == item.size() ||
            item.find('=', equals + 1) != string::npos || args.count(item.substr(0, equals))) {
            throw Fault{Status::Syntax};
        }
        args[item.substr(0, equals)] = item.substr(equals + 1);
    }
    return {command, args, false};
}

void engine::allow_keys(const Args& args, initializer_list<const char*> allowed) {
    for (const auto& item : args) {
        bool known = false;
        for (const char* key : allowed) known = known || item.first == key;
        if (!known) throw Fault{Status::BadArg};
    }
}

string engine::require_arg(const Args& args, const string& key) {
    auto it = args.find(key);
    if (it == args.end()) throw Fault{Status::BadArg};
    return it->second;
}

i64 engine::int_arg(const Args& args, const string& key, optional<i64> fallback, i64 low, i64 high) {
    auto it = args.find(key);
    if (it == args.end()) {
        if (!fallback) throw Fault{Status::BadArg};
        return *fallback;
    }
    if (it->second.empty() || !all_of(it->second.begin(), it->second.end(), ::isdigit)) {
        throw Fault{Status::BadArg};
    }
    i64 value = 0;
    try {
        value = stoll(it->second);
    } catch (...) {
        throw Fault{Status::Range};
    }
    if (value < low || value > high) throw Fault{Status::Range};
    return value;
}

string engine::enum_arg(const Args& args, const string& key, initializer_list<const char*> allowed,
                        optional<string> fallback) {
    string value;
    auto it = args.find(key);
    if (it == args.end()) {
        if (!fallback) throw Fault{Status::BadArg};
        value = *fallback;
    } else {
        value = it->second;
    }
    for (const char* item : allowed) {
        if (value == item) return value;
    }
    throw Fault{Status::BadArg};
}

string engine::token_arg(const Args& args, const string& key, optional<string> fallback) {
    string value;
    auto it = args.find(key);
    if (it == args.end()) {
        if (!fallback) throw Fault{Status::BadArg};
        value = *fallback;
    } else {
        value = it->second;
    }
    if (!is_word(value, 24)) throw Fault{Status::BadArg};
    return value;
}
