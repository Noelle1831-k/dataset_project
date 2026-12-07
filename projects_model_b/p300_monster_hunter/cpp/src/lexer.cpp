#include "common.hpp"
#include <cctype>
#include <climits>
#include <limits>

using namespace std;
using namespace engine;

namespace {
bool idCharacter(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_';
}

bool uppercaseWord(const string &token) {
    if (token.empty()) {
        return false;
    }
    for (char ch : token) {
        if (!isupper(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}
}  // namespace

string engine::statusCode(Status status) {
    switch (status) {
    case Status::Ok:
        return "OK";
    case Status::BadArg:
        return "BAD_ARG";
    case Status::UnknownCmd:
        return "UNKNOWN_CMD";
    case Status::DupId:
        return "DUP_ID";
    case Status::NoHunter:
        return "NO_HUNTER";
    case Status::NoMonster:
        return "NO_MONSTER";
    case Status::Tier:
        return "TIER";
    case Status::Coins:
        return "COINS";
    case Status::NoHistory:
        return "NO_HISTORY";
    }
    return "BAD_ARG";
}

bool engine::parseLine(const string &line, ParsedLine &parsed) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty() || tokens[0][0] == '#') {
        return false;
    }
    if (!uppercaseWord(tokens[0])) {
        throw ProtocolError{Status::UnknownCmd};
    }
    if (tokens.size() > 9) {
        throw ProtocolError{Status::BadArg};
    }
    parsed.command = tokens[0];
    parsed.args.clear();
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &item = tokens[index];
        const size_t equals = item.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= item.size() ||
            item.find('=', equals + 1) != string::npos) {
            throw ProtocolError{Status::BadArg};
        }
        const string key = item.substr(0, equals);
        const string value = item.substr(equals + 1);
        const char first = key[0];
        if (!isalpha(static_cast<unsigned char>(first))) {
            throw ProtocolError{Status::BadArg};
        }
        for (char ch : key) {
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
                throw ProtocolError{Status::BadArg};
            }
        }
        if (parsed.args.find(key) != parsed.args.end()) {
            throw ProtocolError{Status::BadArg};
        }
        parsed.args[key] = value;
    }
    return true;
}

i64 engine::parseInteger(const string &value, i64 low, i64 high, Status code) {
    if (value.empty()) {
        throw ProtocolError{code};
    }
    size_t index = 0;
    bool negative = false;
    if (value[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= value.size()) {
        throw ProtocolError{code};
    }
    const i64 magnitudeLimit = max(low < 0 ? -low : low, high < 0 ? -high : high);
    i64 magnitude = 0;
    for (; index < value.size(); ++index) {
        const char ch = value[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw ProtocolError{code};
        }
        if (magnitude > (magnitudeLimit - (ch - '0')) / 10) {
            throw ProtocolError{code};
        }
        magnitude = magnitude * 10 + (ch - '0');
    }
    const i64 number = negative ? -magnitude : magnitude;
    if (number < low || number > high) {
        throw ProtocolError{code};
    }
    return number;
}

string engine::parseId(const string &value) {
    if (value.empty() || value.size() > 10) {
        throw ProtocolError{Status::BadArg};
    }
    for (char ch : value) {
        if (!idCharacter(ch)) {
            throw ProtocolError{Status::BadArg};
        }
    }
    return value;
}

void engine::requireKeys(const Args &args, const vector<string> &required,
                         const vector<string> &optional) {
    for (const string &key : required) {
        if (args.find(key) == args.end()) {
            throw ProtocolError{Status::BadArg};
        }
    }
    for (const auto &entry : args) {
        bool allowed = false;
        for (const string &key : required) {
            allowed = allowed || entry.first == key;
        }
        for (const string &key : optional) {
            allowed = allowed || entry.first == key;
        }
        if (!allowed) {
            throw ProtocolError{Status::BadArg};
        }
    }
}

string engine::literal(const string &value, const vector<string> &choices,
                       Status code) {
    for (const string &choice : choices) {
        if (value == choice) {
            return value;
        }
    }
    throw ProtocolError{code};
}
