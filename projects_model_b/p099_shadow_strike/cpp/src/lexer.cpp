#include "common.hpp"
#include <cctype>
#include <climits>

using namespace std;
using namespace engine;

bool engine::has_key(const map<string, string> &args, const string &key) {
    return args.find(key) != args.end();
}

Parsed engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty() || parts.size() > 18) {
        throw Fault("SYNTAX");
    }
    const string &command = parts[0];
    for (char ch : command) {
        if (ch < 'A' || ch > 'Z') {
            throw Fault("SYNTAX");
        }
    }
    Parsed parsed;
    parsed.command = command;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        size_t split = part.find('=');
        if (split == string::npos || split == 0) {
            throw Fault("SYNTAX");
        }
        string key = part.substr(0, split);
        string value = part.substr(split + 1);
        for (char ch : key) {
            if (ch < 'a' || ch > 'z') {
                if (ch != '_') {
                    throw Fault("SYNTAX");
                }
            }
        }
        if (key.empty() || has_key(parsed.args, key)) {
            throw Fault("SYNTAX");
        }
        parsed.args[key] = value;
    }
    return parsed;
}

i64 engine::parseInteger(const string &text) {
    if (text.empty()) {
        throw Fault("SYNTAX");
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (index >= text.size()) {
        throw Fault("SYNTAX");
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw Fault("SYNTAX");
        }
        int digit = ch - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            throw Fault("RANGE");
        }
        value = value * 10 + digit;
    }
    return negative ? -value : value;
}

void engine::ensureKeys(const map<string, string> &args,
                        const vector<string> &allowed) {
    for (const auto &pair : args) {
        if (find(allowed.begin(), allowed.end(), pair.first) == allowed.end()) {
            throw Fault("SYNTAX");
        }
    }
}

i64 engine::requireInt(const map<string, string> &args, const string &key,
                       i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) {
        throw Fault("SYNTAX");
    }
    i64 value = parseInteger(found->second);
    if (value < low || value > high) {
        throw Fault("RANGE");
    }
    return value;
}

i64 engine::optionalInt(const map<string, string> &args, const string &key,
                        i64 low, i64 high, i64 fallback) {
    if (!has_key(args, key)) {
        return fallback;
    }
    return requireInt(args, key, low, high);
}

string engine::requireId(const map<string, string> &args, const string &key) {
    auto found = args.find(key);
    if (found == args.end()) {
        throw Fault("SYNTAX");
    }
    const string &value = found->second;
    if (value.empty() || value.size() > 16) {
        throw Fault("SYNTAX");
    }
    for (char ch : value) {
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) {
            throw Fault("SYNTAX");
        }
    }
    return value;
}
