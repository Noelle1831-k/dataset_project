#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

namespace {
string trim_copy(const string& raw) {
    size_t begin = 0;
    while (begin < raw.size() && isspace(static_cast<unsigned char>(raw[begin]))) {
        ++begin;
    }
    size_t end = raw.size();
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        --end;
    }
    return raw.substr(begin, end - begin);
}
}

namespace engine {
namespace lexer {

optional<ParsedLine> parse_line(const string& raw) {
    string text = trim_copy(raw);
    if (text.empty()) {
        return nullopt;
    }
    istringstream input(text);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    if (tokens.size() > 9) {
        throw Error("SYNTAX");
    }
    const string command = tokens.front();
    for (char ch : command) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            throw Error("SYNTAX");
        }
    }
    ParsedLine parsed;
    parsed.command = command;
    for (char& ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    parsed.parts.assign(tokens.begin() + 1, tokens.end());
    return parsed;
}

i64 decode_int(const string& text, i64 low, i64 high) {
    if (text.empty() || text.size() > 12) {
        throw Error("ARG");
    }
    size_t index = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (index == text.size()) {
        throw Error("ARG");
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw Error("ARG");
        }
        value = value * 10 + (ch - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        throw Error("RANGE");
    }
    return value;
}

map<string, string> parse_args(const vector<string>& parts, const vector<string>& allowed) {
    map<string, string> args;
    for (const string& token : parts) {
        size_t first = token.find('=');
        if (first == string::npos || first != token.rfind('=')) {
            throw Error("SYNTAX");
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        if (key.empty() || value.empty() || key != [&] {
                string lowered = key;
                for (char& ch : lowered) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
                return lowered;
            }()) {
            throw Error("ARG");
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            throw Error("ARG");
        }
        if (args.find(key) != args.end()) {
            throw Error("ARG");
        }
        args[key] = value;
    }
    return args;
}

}
}
