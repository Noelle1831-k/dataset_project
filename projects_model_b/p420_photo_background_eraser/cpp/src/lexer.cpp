#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::lexer;

ParsedLine lexer::parse_line(const string &line) {
    ParsedLine parsed;
    istringstream input(line);
    string token;
    if (!(input >> parsed.command)) {
        return parsed;
    }
    for (char &ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    while (input >> token) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals != token.rfind('=') ||
            equals == 0 || equals + 1 == token.size()) {
            throw Failure(Status::BadArg, "BAD_SYNTAX");
        }
        string key = token.substr(0, equals);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (parsed.args.count(key) != 0) {
            throw Failure(Status::BadArg, "BAD_SYNTAX");
        }
        parsed.args[key] = token.substr(equals + 1);
    }
    return parsed;
}

vector<string> lexer::require_args(const map<string, string> &args,
                                   initializer_list<const char *> keys) {
    if (args.size() != keys.size()) {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    vector<string> values;
    for (const char *key : keys) {
        auto found = args.find(key);
        if (found == args.end()) {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
        values.push_back(found->second);
    }
    return values;
}

string lexer::decode_id(const string &raw) {
    if (raw.empty() || raw.size() > 32) {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    for (unsigned char ch : raw) {
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
    }
    return raw;
}

i64 lexer::decode_int(const string &raw, i64 low, i64 high) {
    if (raw.empty()) {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    i64 value = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
        int digit = ch - '0';
        if (value > (numeric_limits<i64>::max() - digit) / 10) {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
        value = value * 10 + digit;
        if (value > high) {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
    }
    if (value < low) {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    return value;
}

int lexer::decode_color(const string &raw) {
    string body = (!raw.empty() && raw[0] == '#') ? raw.substr(1) : raw;
    if (body.size() != 6) {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    int value = 0;
    for (char ch : body) {
        if (!isxdigit(static_cast<unsigned char>(ch))) {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
        value = value * 16 + (ch >= '0' && ch <= '9' ? ch - '0' : toupper(ch) - 'A' + 10);
    }
    return value;
}

string lexer::color_text(int value) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "#%06X", value);
    return string(buffer);
}
