#include "common.hpp"

using namespace std;

namespace engine {

vector<string> tokenize(const string& line) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < line.size(); ++index) {
        const char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

string commandOf(const vector<string>& tokens) {
    if (tokens.empty()) {
        throw EngineError(Status::Syntax);
    }
    string command = tokens[0];
    for (size_t index = 0; index < command.size(); ++index) {
        command[index] = static_cast<char>(toupper(static_cast<unsigned char>(command[index])));
    }
    return command;
}

map<string, string> parsePairs(const vector<string>& tokens, const vector<string>& allowed) {
    map<string, string> pairs;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& raw = tokens[index];
        const size_t at = raw.find('=');
        if (at == string::npos || at == 0 || at + 1 >= raw.size()) {
            throw EngineError(Status::Syntax);
        }
        string key = raw.substr(0, at);
        for (size_t pos = 0; pos < key.size(); ++pos) {
            key[pos] = static_cast<char>(tolower(static_cast<unsigned char>(key[pos])));
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            throw EngineError(Status::Arg);
        }
        if (pairs.count(key) != 0) {
            throw EngineError(Status::Arg);
        }
        pairs[key] = raw.substr(at + 1);
    }
    return pairs;
}

i64 parseInteger(const string& raw, i64 minimum, i64 maximum) {
    if (raw.empty()) {
        throw EngineError(Status::Arg);
    }
    const size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        throw EngineError(Status::Arg);
    }
    if (raw.size() - start > 1 && raw[start] == '0') {
        throw EngineError(Status::Arg);
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            throw EngineError(Status::Arg);
        }
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const exception&) {
        throw EngineError(Status::Range);
    }
    if (value < minimum || value > maximum) {
        throw EngineError(Status::Range);
    }
    return value;
}

string parseIdent(const string& raw, size_t maxLength) {
    if (raw.size() > maxLength) {
        throw EngineError(Status::Arg);
    }
    for (size_t index = 0; index < raw.size(); ++index) {
        const char ch = raw[index];
        const bool digit = ch >= '0' && ch <= '9';
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !letter && ch != '_' && ch != '-') {
            throw EngineError(Status::Arg);
        }
    }
    return raw;
}

string statusName(Status code) {
    switch (code) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::Arg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Dup: return "DUP";
        case Status::NotFound: return "NOTFOUND";
        case Status::Empty: return "EMPTY";
        case Status::Policy: return "POLICY";
        case Status::BadState: return "STATUS";
        default: return "UNKNOWN";
    }
}

}  // namespace engine
