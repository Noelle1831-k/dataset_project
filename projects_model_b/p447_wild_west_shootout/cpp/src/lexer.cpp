#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

vector<string> engine::lex_tokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Parsed engine::lex_command(const string& line) {
    Parsed parsed;
    auto tokens = lex_tokenize(line);
    if (tokens.empty() || tokens.front().rfind("#", 0) == 0) {
        return parsed;
    }
    parsed.actionable = true;
    parsed.command = tokens.front();
    for (char& ch : parsed.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t equals = token.find('=');
        if (equals == string::npos || equals != token.rfind('=')
            || equals == 0 || equals + 1 == token.size()) {
            throw LexError("SYNTAX");
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (parsed.args.count(key) != 0) {
            throw LexError("SYNTAX");
        }
        parsed.args[key] = value;
    }
    return parsed;
}

i64 engine::lex_parse_int(const string& text, i64 low, i64 high) {
    string body = (!text.empty() && text.front() == '-') ? text.substr(1) : text;
    if (body.empty()) {
        throw LexError("ARG");
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            throw LexError("ARG");
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception&) {
        throw LexError("RANGE");
    }
    if (value < low || value > high) {
        throw LexError("RANGE");
    }
    return value;
}

void engine::lex_require(const map<string, string>& args,
                         const vector<string>& required,
                         const vector<string>& optional) {
    for (const string& key : required) {
        if (args.count(key) == 0) {
            throw LexError("ARG");
        }
    }
    map<string, bool> allowed;
    for (const string& key : required) {
        allowed[key] = true;
    }
    for (const string& key : optional) {
        allowed[key] = true;
    }
    for (const auto& entry : args) {
        if (allowed.count(entry.first) == 0) {
            throw LexError("ARG");
        }
    }
}
