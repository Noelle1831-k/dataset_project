#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 engine::decodeInteger(const string& token, i64 low, i64 high, const string& code) {
    if (token.empty()) {
        throw CommandError(code);
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            throw CommandError(code);
        }
    }
    if (token.size() > 1 && token[0] == '0') {
        throw CommandError(code);
    }
    i64 value = 0;
    for (char ch : token) {
        value = value * 10 + static_cast<i64>(ch - '0');
        if (value > high) {
            throw CommandError(code);
        }
    }
    if (value < low) {
        throw CommandError(code);
    }
    return value;
}

map<string, string> engine::decodeOptions(const vector<string>& tokens) {
    map<string, string> options;
    for (const string& token : tokens) {
        const size_t at = token.find('=');
        if (at == string::npos || at == 0 || at == token.size() - 1 ||
            token.rfind('=') != at) {
            throw CommandError("BAD_OPTION");
        }
        const string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        if (options.count(key) != 0) {
            throw CommandError("BAD_OPTION");
        }
        options.emplace(key, value);
    }
    return options;
}
