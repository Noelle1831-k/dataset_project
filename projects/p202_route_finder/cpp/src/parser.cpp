#include "app.hpp"
#include <cctype>
#include <climits>

using namespace std;

long long parse_integer(const string &token) {
    if (token.empty()) {
        throw ParseError{"BAD_ARGS"};
    }
    size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size()) {
        throw ParseError{"BAD_ARGS"};
    }
    for (size_t index = start; index < token.size(); index += 1) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw ParseError{"BAD_ARGS"};
        }
    }
    long long value = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        value = value * 10 + (token[index] - '0');
        if (value > INT_MAX) {
            throw ParseError{"DOMAIN"};
        }
    }
    return token[0] == '-' ? -value : value;
}

int bounded(const string &token, int low, int high) {
    long long value = parse_integer(token);
    if (value < low || value > high) {
        throw ParseError{"DOMAIN"};
    }
    return static_cast<int>(value);
}

string parse_road_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        throw ParseError{"DOMAIN"};
    }
    for (char letter : token) {
        unsigned char value = static_cast<unsigned char>(letter);
        if (!isalnum(value) && value != '_') {
            throw ParseError{"DOMAIN"};
        }
    }
    return token;
}

Road parse_add(const vector<string> &args) {
    if (args.size() != 6) {
        throw ParseError{"BAD_ARGS"};
    }
    return Road{parse_road_id(args[0]), bounded(args[1], 1, 9999),
        bounded(args[2], 1, 9999), bounded(args[3], 1, 1000000),
        bounded(args[4], 1, 10), bounded(args[5], 1, 10)};
}

Road parse_update(const vector<string> &args) {
    if (args.size() != 4) {
        throw ParseError{"BAD_ARGS"};
    }
    return Road{parse_road_id(args[0]), 0, 0, bounded(args[1], 1, 1000000),
        bounded(args[2], 1, 10), bounded(args[3], 1, 10)};
}

string parse_delete(const vector<string> &args) {
    if (args.size() != 1) {
        throw ParseError{"BAD_ARGS"};
    }
    return parse_road_id(args[0]);
}

RouteArgs parse_route(const vector<string> &args) {
    if (args.size() != 2) {
        throw ParseError{"BAD_ARGS"};
    }
    return RouteArgs{bounded(args[0], 1, 9999), bounded(args[1], 1, 9999)};
}

RankArgs parse_rank(const vector<string> &args) {
    if (args.size() != 3) {
        throw ParseError{"BAD_ARGS"};
    }
    return RankArgs{bounded(args[0], 1, 2000), bounded(args[1], 1, 10),
        bounded(args[2], 1, 10)};
}
