#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int engine::parse_int(const string &token, int low, int high) {
    if (token.empty()) {
        throw EngineError(Status::Syntax, "ERR SYNTAX");
    }
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) {
        throw EngineError(Status::Syntax, "ERR SYNTAX");
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw EngineError(Status::Syntax, "ERR SYNTAX");
        }
    }
    long long value = 0;
    try {
        value = stoll(token);
    } catch (const exception &) {
        throw EngineError(Status::BadArg, "ERR ARG");
    }
    if (value < low || value > high) {
        throw EngineError(Status::BadArg, "ERR ARG");
    }
    return static_cast<int>(value);
}

string engine::parse_loop_id(const string &token) {
    if (token.empty() || token.size() > 12 || token[0] < 'a' || token[0] > 'z') {
        throw EngineError(Status::BadArg, "ERR ARG");
    }
    for (char character : token) {
        bool lower = character >= 'a' && character <= 'z';
        bool digit = character >= '0' && character <= '9';
        if (!lower && !digit && character != '_') {
            throw EngineError(Status::BadArg, "ERR ARG");
        }
    }
    return token;
}

string engine::parse_quality(const string &token) {
    for (const string &quality : qualities()) {
        if (quality == token) {
            return token;
        }
    }
    throw EngineError(Status::BadArg, "ERR ARG");
}

void engine::expect_arity(const vector<string> &tokens, size_t count) {
    if (tokens.size() != count) {
        throw EngineError(Status::Syntax, "ERR SYNTAX");
    }
}
