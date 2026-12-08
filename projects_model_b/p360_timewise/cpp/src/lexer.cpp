#include "common.hpp"

using namespace std;
using namespace engine;

optional<Line> engine::lex_line(const string& raw) {
    stringstream stream(raw);
    string verb;
    if (!(stream >> verb)) return nullopt;
    for (char& ch : verb) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    Line line;
    line.verb = verb;
    string token;
    while (stream >> token) line.args.push_back(token);
    return line;
}

i64 engine::parse_int(const string& token, i64 low, i64 high) {
    if (token.empty()) throw CommandError("BAD_ARG");
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) throw CommandError("BAD_ARG");
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw CommandError("BAD_ARG");
        }
    }
    i64 value = 0;
    for (size_t index = start; index < token.size(); ++index) {
        value = value * 10 + (token[index] - '0');
        if (value > 1000000) throw CommandError("BAD_ARG");
    }
    if (start == 1) value = -value;
    if (value < low || value > high) throw CommandError("BAD_ARG");
    return value;
}

void engine::require_arity(const vector<string>& args, size_t expected) {
    if (args.size() != expected) throw CommandError("SYNTAX");
}

string engine::parse_name(const string& token, size_t limit) {
    if (token.empty() || token.size() > limit) throw CommandError("BAD_ARG");
    for (unsigned char ch : token) {
        if (!isalnum(ch) && ch != '_' && ch != '-') throw CommandError("BAD_ARG");
    }
    return token;
}

string engine::parse_status(const string& token, bool allow_all) {
    string value = token;
    for (char& ch : value) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    bool valid = value == "OPEN" || value == "ACTIVE" || value == "DONE";
    if (allow_all && value == "ALL") valid = true;
    if (!valid) throw CommandError("BAD_ARG");
    return value;
}
