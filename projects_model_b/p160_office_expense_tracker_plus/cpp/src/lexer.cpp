#include "common.hpp"

using namespace std;
using namespace engine;

Parsed engine::parse_line(const string &line) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        throw CommandError("SYNTAX");
    }
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (char ch : command) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            throw CommandError("SYNTAX");
        }
    }
    Parsed parsed;
    parsed.command = command;
    parsed.args.assign(tokens.begin() + 1, tokens.end());
    return parsed;
}

void engine::expect_arity(const vector<string> &args, size_t low, size_t high) {
    if (args.size() < low || args.size() > high) {
        throw CommandError("SYNTAX");
    }
}

string engine::decode_id(const string &token) {
    if (token.empty() || token.size() > MAX_TOKEN_LEN) {
        throw CommandError("ARG");
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw CommandError("ARG");
        }
    }
    return token;
}

string engine::decode_category(const string &token) {
    return decode_id(token);
}

string engine::decode_scope(const string &token) {
    return token == "*" ? token : decode_id(token);
}

static i64 decode_unsigned(const string &token, i64 maximum) {
    if (token.empty() || token.size() > 10) {
        throw CommandError("ARG");
    }
    for (char ch : token) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw CommandError("ARG");
        }
    }
    i64 value = 0;
    try {
        value = stoll(token);
    } catch (const exception &) {
        throw CommandError("ARG");
    }
    if (value < 0 || value > maximum) {
        throw CommandError("RANGE");
    }
    return value;
}

i64 engine::decode_amount(const string &token) {
    return decode_unsigned(token, MAX_AMOUNT);
}

int engine::decode_steps(const string &token) {
    return static_cast<int>(decode_unsigned(token, MAX_STEPS));
}

int engine::decode_top(const string &token) {
    return static_cast<int>(decode_unsigned(token, MAX_STEPS));
}
