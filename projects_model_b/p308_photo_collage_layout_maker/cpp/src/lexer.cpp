#include "common.hpp"

#include <climits>

using namespace std;
using namespace engine;

const char* engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Exists: return "EXISTS";
        case Status::Full: return "FULL";
        case Status::Range: return "RANGE";
        case Status::Syntax: return "SYNTAX";
        default: return "OK";
    }
}

i64 engine::parse_int(const string& raw, i64 low, i64 high) {
    if (raw.empty()) {
        throw ProtocolError(Status::Syntax);
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        throw ProtocolError(Status::Syntax);
    }
    i64 value = 0;
    for (size_t i = start; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            throw ProtocolError(Status::Syntax);
        }
        value = value * 10 + (raw[i] - '0');
        if (value > 1000000000LL) {
            throw ProtocolError(Status::Range);
        }
    }
    if (raw[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        throw ProtocolError(Status::Range);
    }
    return value;
}

string engine::parse_ident(const string& raw) {
    if (raw.size() < 1 || raw.size() > 24) {
        throw ProtocolError(Status::BadArg);
    }
    for (char ch : raw) {
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_' || ch == '-')) {
            throw ProtocolError(Status::BadArg);
        }
    }
    return raw;
}

IntPair engine::parse_pair(const string& raw, i64 low, i64 high) {
    size_t first = raw.find('x');
    if (first == string::npos || raw.rfind('x') != first) {
        throw ProtocolError(Status::Syntax);
    }
    return {parse_int(raw.substr(0, first), low, high),
            parse_int(raw.substr(first + 1), low, high)};
}

Command engine::parse_line(const string& line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return {true, "", {}};
    }
    if (parts.size() > 24) {
        throw ProtocolError(Status::Syntax);
    }
    string command = parts[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    FieldMap fields;
    for (size_t i = 1; i < parts.size(); ++i) {
        size_t equals = parts[i].find('=');
        if (equals == string::npos) {
            throw ProtocolError(Status::Syntax);
        }
        string key = parts[i].substr(0, equals);
        string value = parts[i].substr(equals + 1);
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (key.empty() || value.empty() || fields.count(key) > 0) {
            throw ProtocolError(Status::Syntax);
        }
        fields[key] = value;
    }
    return {false, command, fields};
}

void engine::require_exact(const FieldMap& fields, const vector<string>& required,
                           const vector<string>& optional) {
    for (const auto& entry : fields) {
        bool allowed = find(required.begin(), required.end(), entry.first) != required.end();
        if (!allowed) {
            allowed = find(optional.begin(), optional.end(), entry.first) != optional.end();
        }
        if (!allowed) {
            throw ProtocolError(Status::Syntax);
        }
    }
    for (const string& key : required) {
        if (fields.count(key) == 0) {
            throw ProtocolError(Status::Syntax);
        }
    }
}
