#include "common.hpp"

#include <stdexcept>

namespace engine {
using namespace std;

string statusCode(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::Number: return "NUMBER";
        case Status::Arg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Dup: return "DUP";
        case Status::NotFound: return "NOTFOUND";
        case Status::Capacity: return "CAPACITY";
        case Status::Funds: return "FUNDS";
        case Status::Rollback: return "ROLLBACK";
        case Status::State: return "STATE";
        case Status::Command: return "COMMAND";
        default: return "OK";
    }
}

bool LexRequest::has(const string &key) const {
    return fields.find(key) != fields.end();
}

string LexRequest::get(const string &key) const {
    auto found = fields.find(key);
    return found == fields.end() ? string() : found->second;
}

bool parseRequest(const string &line, LexRequest &request) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    request.command.clear();
    request.fields.clear();
    if (tokens.empty()) {
        return false;
    }
    if (static_cast<int>(tokens.size()) - 1 > MAX_LINE_FIELDS) {
        throw EngineError(Status::Arg);
    }
    request.command = tokens.front();
    for (char &ch : request.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        size_t equals = tokens[index].find('=');
        if (equals == string::npos) {
            throw EngineError(Status::Syntax);
        }
        string key = tokens[index].substr(0, equals);
        string value = tokens[index].substr(equals + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || value.empty() ||
            request.fields.find(key) != request.fields.end()) {
            throw EngineError(Status::Arg);
        }
        request.fields[key] = value;
    }
    return true;
}

i64 parseIntStrict(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw EngineError(Status::Number);
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        throw EngineError(Status::Number);
    }
    i64 magnitude = 0;
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw EngineError(Status::Number);
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 1000000000000000LL) {
            throw EngineError(Status::Range);
        }
    }
    i64 value = start == 1 ? -magnitude : magnitude;
    if (value < low || value > high) {
        throw EngineError(Status::Range);
    }
    return value;
}

void validateFields(const map<string, string> &fields,
                    const vector<string> &allowed,
                    const vector<string> &required) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw EngineError(Status::Arg);
        }
    }
    for (const string &key : required) {
        if (fields.find(key) == fields.end()) {
            throw EngineError(Status::Arg);
        }
    }
}

}  // namespace engine
