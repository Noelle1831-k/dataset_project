#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

const char *engine::statusCode(Status status) {
    switch (status) {
    case Status::Ok:
        return "OK";
    case Status::BadSyntax:
        return "BAD_SYNTAX";
    case Status::BadArg:
        return "BAD_ARG";
    case Status::UnknownCommand:
        return "UNKNOWN_COMMAND";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Duplicate:
        return "DUPLICATE";
    case Status::Capacity:
        return "CAPACITY";
    case Status::DuplicatePlayer:
        return "DUPLICATE_PLAYER";
    case Status::PlayerRange:
        return "PLAYER_RANGE";
    case Status::Duration:
        return "DURATION";
    case Status::GamePlanned:
        return "GAME_PLANNED";
    case Status::MissingAttendee:
        return "MISSING_ATTENDEE";
    case Status::NoPlan:
        return "NO_PLAN";
    }
    return "BAD_ARG";
}

vector<string> engine::lexSplit(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        const size_t start = index;
        while (index < line.size() &&
               !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

LexedCommand engine::lexDecode(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw ProtocolFault(Status::BadSyntax);
    }
    LexedCommand command;
    command.name = tokens.front();
    for (char &ch : command.name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (command.name == "EXIT" || command.name == "QUIT") {
        if (tokens.size() != 1) {
            throw ProtocolFault(Status::BadArg);
        }
        return command;
    }
    for (size_t index = 1; index < tokens.size(); index += 1) {
        const string &token = tokens[index];
        const size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size()) {
            throw ProtocolFault(Status::BadSyntax);
        }
        string key = token.substr(0, equals);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (command.fields.count(key) != 0) {
            throw ProtocolFault(Status::BadSyntax);
        }
        command.fields[key] = token.substr(equals + 1);
    }
    return command;
}

void engine::lexRequireFields(const map<string, string> &fields,
                              const vector<string> &required,
                              const vector<string> &optional) {
    for (const auto &entry : fields) {
        if (find(required.begin(), required.end(), entry.first) == required.end() &&
            find(optional.begin(), optional.end(), entry.first) == optional.end()) {
            throw ProtocolFault(Status::BadArg);
        }
    }
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            throw ProtocolFault(Status::BadArg);
        }
    }
}

i64 engine::lexInt(const string &token, i64 low, i64 high) {
    if (token.empty()) {
        throw ProtocolFault(Status::BadArg);
    }
    size_t index = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (index == token.size() || token.size() - index > 18) {
        throw ProtocolFault(Status::BadArg);
    }
    unsigned long long value = 0;
    for (; index < token.size(); index += 1) {
        const char ch = token[index];
        if (ch < '0' || ch > '9') {
            throw ProtocolFault(Status::BadArg);
        }
        value = value * 10 + static_cast<unsigned long long>(ch - '0');
    }
    i64 signedValue = static_cast<i64>(value);
    if (token[0] == '-') {
        signedValue = -signedValue;
    }
    if (signedValue < low || signedValue > high) {
        throw ProtocolFault(Status::BadArg);
    }
    return signedValue;
}

string engine::lexWord(const string &token) {
    if (token.empty() || token.size() > 32) {
        throw ProtocolFault(Status::BadArg);
    }
    for (const char ch : token) {
        const bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            throw ProtocolFault(Status::BadArg);
        }
    }
    return token;
}
