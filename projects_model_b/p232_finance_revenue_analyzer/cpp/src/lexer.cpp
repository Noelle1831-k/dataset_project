#include "common.hpp"
#include <cctype>
using namespace std;

namespace engine {

Command lex_parse(const string& line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) throw CliError(Status::Syntax);
    string command = parts[0];
    for (char& ch : command) ch = static_cast<char>(toupper(ch));
    if (command.empty()) throw CliError(Status::Syntax);
    for (char ch : command) {
        if (!((ch >= 'A' && ch <= 'Z') || ch == '_')) throw CliError(Status::Syntax);
    }
    map<string, string> args;
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& part = parts[i];
        size_t equals = part.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == part.size()) {
            throw CliError(Status::Syntax);
        }
        string key = part.substr(0, equals);
        string value = part.substr(equals + 1);
        if (args.count(key) != 0) throw CliError(Status::Syntax);
        args[key] = value;
    }
    return Command{command, args};
}

void lex_check(const map<string, string>& args,
               const vector<string>& allowed,
               const vector<string>& required) {
    for (const auto& entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw CliError(Status::Syntax);
        }
    }
    for (const string& key : required) {
        if (args.count(key) == 0) throw CliError(Status::Arg);
    }
}

i64 lex_int(const string& text, i64 low, i64 high) {
    size_t index = 0;
    bool negative = false;
    if (!text.empty() && text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) throw CliError(Status::Arg);
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') throw CliError(Status::Arg);
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) value = -value;
    if (value < low || value > high) throw CliError(Status::Range);
    return value;
}

const char* status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::Arg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::State: return "STATE";
        case Status::Empty: return "EMPTY";
        default: return "OK";
    }
}
}
