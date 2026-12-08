#include "common.hpp"

#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

ParsedLine engine::parse_line(const string &line) {
    istringstream stream(line);
    string token;
    if (!(stream >> token)) throw CommandError("EMPTY");
    string command = token;
    for (char &ch : command) ch = static_cast<char>(toupper(ch));
    if (command.size() > 16 || !isalpha(static_cast<unsigned char>(command[0]))) {
        throw CommandError("SYNTAX");
    }
    for (char ch : command) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') throw CommandError("SYNTAX");
    }
    ParsedLine parsed;
    parsed.command = command;
    while (stream >> token) {
        size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size()
            || token.find('=', equal + 1) != string::npos) {
            throw CommandError("SYNTAX");
        }
        string key = token.substr(0, equal);
        string value = token.substr(equal + 1);
        if (key.empty() || key.size() > 16 || !islower(static_cast<unsigned char>(key[0]))) {
            throw CommandError("SYNTAX");
        }
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch))
                && ch != '_') throw CommandError("SYNTAX");
        }
        if (parsed.options.count(key) != 0) throw CommandError("ARG");
        parsed.options[key] = value;
    }
    return parsed;
}

i64 engine::parse_integer(const string &raw, i64 low, i64 high) {
    if (raw.empty()) throw CommandError("ARG");
    size_t index = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (index == raw.size()) throw CommandError("ARG");
    for (size_t i = index; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) throw CommandError("ARG");
    }
    i64 value = 0;
    try {
        size_t consumed = 0;
        value = stoll(raw, &consumed);
        if (consumed != raw.size()) throw CommandError("ARG");
    } catch (const CommandError &) {
        throw;
    } catch (const exception &) {
        throw CommandError("RANGE");
    }
    if (value < low || value > high) throw CommandError("RANGE");
    return value;
}

bool engine::parse_flag(const string &raw) {
    return parse_integer(raw, 0, 1) == 1;
}

string engine::parse_identifier(const string &raw) {
    if (raw.empty() || raw.size() > 16) throw CommandError("ARG");
    for (char ch : raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw CommandError("ARG");
        }
    }
    return raw;
}

void engine::require_exact(const Options &options, const vector<string> &keys) {
    if (options.size() != keys.size()) throw CommandError("ARG");
    for (const string &key : keys) {
        if (options.count(key) == 0) throw CommandError("ARG");
    }
}
