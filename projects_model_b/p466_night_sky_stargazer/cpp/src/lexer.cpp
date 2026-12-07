#include "common.hpp"
using namespace std;
using namespace engine;

string engine::statusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_VALUE";
        case Status::BadId: return "BAD_ID";
        case Status::BadField: return "BAD_FIELD";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Exists: return "EXISTS";
        case Status::Syntax: return "SYNTAX";
        case Status::RollbackRange: return "ROLLBACK_RANGE";
        case Status::Capacity: return "CAPACITY";
        case Status::Unknown: return "UNKNOWN_COMMAND";
        default: return "OK";
    }
}

void engine::reject(Status status) {
    throw ProtocolError(status);
}

vector<string> engine::lexLine(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 engine::parseInt(const string &text, i64 low, i64 high) {
    size_t start = (text.size() > 0 && (text[0] == '+' || text[0] == '-')) ? 1 : 0;
    if (start >= text.size()) reject(Status::BadArg);
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') reject(Status::BadArg);
    }
    try {
        size_t used = 0;
        const i64 value = stoll(text, &used);
        if (used != text.size() || value < low || value > high) reject(Status::BadArg);
        return value;
    } catch (const exception &) {
        reject(Status::BadArg);
    }
}

string engine::parseIdentifier(const string &text) {
    if (text.empty() || text.size() > 16) reject(Status::BadId);
    for (char ch : text) {
        const bool valid = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
            || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) reject(Status::BadId);
    }
    return text;
}

string engine::parseName(const string &text, bool allowDash, size_t maxLen) {
    if (text.empty() || text.size() > maxLen) reject(Status::BadArg);
    string normalized;
    for (char ch : text) normalized.push_back(static_cast<char>(toupper(ch)));
    for (char ch : normalized) {
        const bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')
            || ch == '_' || (allowDash && ch == '-');
        if (!valid) reject(Status::BadArg);
    }
    return normalized;
}

pair<string, string> engine::splitPair(const string &token) {
    const size_t at = token.find('=');
    if (at == string::npos || at == 0 || at + 1 == token.size()) reject(Status::Syntax);
    string key = token.substr(0, at);
    for (char &ch : key) ch = static_cast<char>(tolower(ch));
    return {key, token.substr(at + 1)};
}
