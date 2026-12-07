#include "common.hpp"
using namespace std;
using namespace engine;

Status Lexer::parseUint(const string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) return Status::BadArg;
    i64 parsed = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') return Status::BadArg;
        parsed = parsed * 10 + (ch - '0');
        if (parsed > high) return Status::BadArg;
    }
    if (parsed < low) return Status::BadArg;
    value = parsed;
    return Status::Ok;
}

bool Lexer::categoryValid(const string &token, bool wildcard) {
    if (wildcard && token == "*") return true;
    if (token.empty() || token.size() > 32) return false;
    if (token[0] < 'a' || token[0] > 'z') return false;
    for (char ch : token) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
                  ch == '_';
        if (!ok) return false;
    }
    return true;
}

bool Lexer::pathValid(const string &token) {
    if (token.empty() || token.size() > 64) return false;
    for (char ch : token) {
        if (isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

Status Lexer::parseLine(const string &line, Request &request) const {
    request = Request{};
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) {
        request.cmd = "SKIP";
        return Status::Ok;
    }
    request.cmd = parts[0];
    for (char &ch : request.cmd) ch = static_cast<char>(toupper(ch));
    if (request.cmd == "EXIT" || request.cmd == "QUIT") {
        if (parts.size() != 1) return Status::Syntax;
        request.cmd = "EXIT";
        return Status::Ok;
    }
    size_t expected = 999;
    if (request.cmd == "REGISTER") expected = 4;
    else if (request.cmd == "UPDATE") expected = 3;
    else if (request.cmd == "REMOVE") expected = 1;
    else if (request.cmd == "FILTER") expected = 3;
    else if (request.cmd == "LEADERBOARD") expected = 1;
    else if (request.cmd == "REPORT") expected = 0;
    else if (request.cmd == "ROLLBACK") expected = 1;
    if (expected == 999 || parts.size() - 1 != expected) return Status::Syntax;
    if (request.cmd == "REGISTER") {
        if (parseUint(parts[1], 1, 999999, request.id) != Status::Ok ||
            !pathValid(parts[2]) ||
            parseUint(parts[3], 0, 2147483647, request.size) != Status::Ok ||
            !categoryValid(parts[4], false)) return Status::BadArg;
        request.path = parts[2];
        request.category = parts[4];
    } else if (request.cmd == "UPDATE") {
        if (parseUint(parts[1], 1, 999999, request.id) != Status::Ok ||
            parseUint(parts[2], 0, 2147483647, request.size) != Status::Ok ||
            !categoryValid(parts[3], false)) return Status::BadArg;
        request.category = parts[3];
    } else if (request.cmd == "REMOVE") {
        if (parseUint(parts[1], 1, 999999, request.id) != Status::Ok) {
            return Status::BadArg;
        }
    } else if (request.cmd == "FILTER") {
        if (!categoryValid(parts[1], true) ||
            parseUint(parts[2], 0, 2147483647, request.low) != Status::Ok ||
            parseUint(parts[3], 0, 2147483647, request.high) != Status::Ok ||
            request.low > request.high) return Status::BadArg;
        request.category = parts[1];
    } else if (request.cmd == "LEADERBOARD") {
        if (parseUint(parts[1], 1, 100, request.limit) != Status::Ok) {
            return Status::BadArg;
        }
    } else if (request.cmd == "ROLLBACK") {
        if (parseUint(parts[1], 0, 10000, request.steps) != Status::Ok) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}
