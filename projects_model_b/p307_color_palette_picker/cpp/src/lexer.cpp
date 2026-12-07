#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

namespace {

int command_arity(const string &command) {
    if (command == "CREATE") {
        return 1;
    }
    if (command == "ADD" || command == "UPDATE" || command == "FILTER") {
        return 3;
    }
    if (command == "REMOVE" || command == "PALETTE" || command == "ROLLBACK") {
        return 2;
    }
    if (command == "EXIT" || command == "QUIT") {
        return 0;
    }
    return -1;
}

}  // namespace

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lex_decode_project(const string &token, string &out) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = token;
    return true;
}

bool engine::lex_decode_hex(const string &token, string &out) {
    if (token.size() != 6) {
        return false;
    }
    for (char ch : token) {
        if (!isxdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    out = token;
    for (char &ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return true;
}

bool engine::lex_decode_uint(const string &token, i64 low, i64 high, i64 &out) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    i64 value = stoll(token);
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::lex_decode_bucket(const string &token, i64 &out) {
    if (token == "*") {
        out = -1;
        return true;
    }
    return lex_decode_uint(token, 0, 15, out);
}

ParseResult engine::lex_parse(const string &line) {
    ParseResult result;
    vector<string> tokens = lex_tokenize(line);
    if (tokens.empty()) {
        result.error = Status::Empty;
        return result;
    }
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    int arity = command_arity(command);
    if (arity < 0) {
        result.error = Status::Unknown;
        return result;
    }
    if (tokens.size() - 1 != static_cast<size_t>(arity)) {
        result.error = Status::Syntax;
        return result;
    }
    result.ok = true;
    result.command = command;
    result.args.assign(tokens.begin() + 1, tokens.end());
    return result;
}

const char *engine::status_code(Status status) {
    switch (status) {
        case Status::Ok:
            return "OK";
        case Status::BadArg:
            return "BAD_ARG";
        case Status::BadId:
            return "BAD_ID";
        case Status::BadHex:
            return "BAD_HEX";
        case Status::BadWeight:
            return "BAD_WEIGHT";
        case Status::BadBucket:
            return "BAD_BUCKET";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::Exists:
            return "EXISTS";
        case Status::Capacity:
            return "CAPACITY";
        case Status::Syntax:
            return "SYNTAX";
        case Status::Unknown:
            return "UNKNOWN";
        case Status::Empty:
            return "EMPTY";
        case Status::Internal:
            return "INTERNAL";
    }
    return "INTERNAL";
}
