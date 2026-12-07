#include "app.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

vector<string> split_tokens(const string &line) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 parse_int(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw ParseError("SYNTAX");
    }
    size_t position = 0;
    i64 value = 0;
    try {
        value = stoll(text, &position);
    } catch (const invalid_argument &) {
        throw ParseError("SYNTAX");
    } catch (const out_of_range &) {
        throw ParseError("RANGE");
    }
    if (position != text.size()) {
        throw ParseError("SYNTAX");
    }
    if (value < low || value > high) {
        throw ParseError("RANGE");
    }
    return value;
}

string parse_id(const string &text) {
    if (text.empty() || text.size() > 32) {
        throw ParseError("SYNTAX");
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            throw ParseError("SYNTAX");
        }
    }
    return text;
}

void require_count(const vector<string> &tokens, size_t expected) {
    if (tokens.size() != expected) {
        throw ParseError("SYNTAX");
    }
}

EnvArgs parse_env_args(const vector<string> &tokens) {
    require_count(tokens, 5);
    EnvArgs args;
    args.env_id = parse_id(tokens[0]);
    args.width = parse_int(tokens[1], 1, 1000000);
    args.height = parse_int(tokens[2], 1, 1000000);
    args.gravity = parse_int(tokens[3], -1000, 1000);
    args.friction = parse_int(tokens[4], 0, 10000);
    return args;
}

BodyArgs parse_body_args(const vector<string> &tokens, const Environment &env) {
    require_count(tokens, 7);
    BodyArgs args;
    args.body_id = parse_id(tokens[1]);
    args.mass = parse_int(tokens[2], 1, 1000);
    args.x = parse_int(tokens[3], 0, env.width);
    args.y = parse_int(tokens[4], 0, env.height);
    args.vx = parse_int(tokens[5], -100000, 100000);
    args.vy = parse_int(tokens[6], -100000, 100000);
    return args;
}
