#include "common.hpp"
using namespace std;
using namespace engine;

ProtocolError::ProtocolError(Status status) : status_(status) {}
Status ProtocolError::status() const { return status_; }

const char *ProtocolError::what() const noexcept {
    switch (status_) {
    case Status::BadArg: return "ERR ARG";
    case Status::NotFound: return "ERR NOT_FOUND";
    case Status::Duplicate: return "ERR DUPLICATE";
    case Status::Empty: return "ERR EMPTY";
    case Status::Range: return "ERR RANGE";
    case Status::Syntax: return "ERR SYNTAX";
    default: return "OK";
    }
}

string engine::statusText(Status status) {
    if (status == Status::BadArg) return "ERR ARG";
    if (status == Status::NotFound) return "ERR NOT_FOUND";
    if (status == Status::Duplicate) return "ERR DUPLICATE";
    if (status == Status::Empty) return "ERR EMPTY";
    if (status == Status::Range) return "ERR RANGE";
    if (status == Status::Syntax) return "ERR SYNTAX";
    return "OK";
}

string engine::toUpper(string text) {
    for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

void engine::checked(const string &text, const string &allowed, size_t lo, size_t hi) {
    if (text.size() < lo || text.size() > hi) throw ProtocolError(Status::BadArg);
    for (char ch : text) if (allowed.find(ch) == string::npos) throw ProtocolError(Status::BadArg);
}

i64 engine::parseUint(const string &raw, i64 lo, i64 hi) {
    if (raw.empty()) throw ProtocolError(Status::BadArg);
    i64 value = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') throw ProtocolError(Status::BadArg);
        value = value * 10 + (ch - '0');
    }
    if (value < lo || value > hi) throw ProtocolError(Status::Range);
    return value;
}

bool engine::parseLine(const string &line, string &command, Fields &fields) {
    istringstream stream(line);
    string first;
    if (!(stream >> first)) return false;
    command = toUpper(first);
    const string commands = "INDEX UPDATE REMOVE REPORT FILTER ROLLBACK EXIT QUIT";
    if (commands.find(command) == string::npos) throw ProtocolError(Status::Syntax);
    string token;
    while (stream >> token) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) throw ProtocolError(Status::Syntax);
        string key = token.substr(0, at);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        for (char ch : key) if (!(islower(static_cast<unsigned char>(ch)) || ch == '_')) throw ProtocolError(Status::Syntax);
        if (fields.count(key)) throw ProtocolError(Status::Syntax);
        fields[key] = token.substr(at + 1);
    }
    return true;
}

void engine::requireOnly(const Fields &fields, const vector<string> &allowed) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) throw ProtocolError(Status::BadArg);
    }
}
