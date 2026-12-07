#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

vector<string> engine::split_tokens(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void engine::require_arity(const vector<string> &tokens, size_t expected) {
    if (tokens.size() != expected) {
        throw EngineError(Status::BadArg, "ARGS");
    }
}

i64 engine::decode_int(const string &token, i64 low, i64 high, const string &code) {
    if (token.empty()) {
        throw EngineError(Status::BadArg, "BAD_INT");
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        throw EngineError(Status::BadArg, "BAD_INT");
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw EngineError(Status::BadArg, "BAD_INT");
        }
    }
    i64 value = 0;
    try {
        value = stoll(token);
    } catch (const exception &) {
        throw EngineError(Status::BadArg, code);
    }
    if (value < low || value > high) {
        throw EngineError(Status::BadArg, code);
    }
    return value;
}

string engine::decode_ident(const string &token) {
    if (token.size() < 2 || token.size() > 12) {
        throw EngineError(Status::BadArg, "BAD_TOKEN");
    }
    if (!islower(static_cast<unsigned char>(token[0]))) {
        throw EngineError(Status::BadArg, "BAD_TOKEN");
    }
    for (char ch : token) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
            throw EngineError(Status::BadArg, "BAD_TOKEN");
        }
    }
    return token;
}

string engine::decode_skill(const string &token, const vector<string> &allowed) {
    for (const string &entry : allowed) {
        if (entry == token) {
            return token;
        }
    }
    throw EngineError(Status::BadArg, "BAD_SKILL");
}

string engine::decode_command(const string &token) {
    if (token.empty()) {
        throw EngineError(Status::BadArg, "BAD_CMD");
    }
    for (char ch : token) {
        if (!isupper(static_cast<unsigned char>(ch))) {
            throw EngineError(Status::BadArg, "BAD_CMD");
        }
    }
    return token;
}
