#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
Parsed lex_parse(const string &line) {
    Parsed parsed;
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        parsed.error = "SYNTAX";
        return parsed;
    }
    parsed.command = tokens[0];
    for (char &letter : parsed.command) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &field = tokens[index];
        const size_t equals = field.find('=');
        if (equals == string::npos || equals == 0 || equals != field.rfind('=') ||
            equals + 1 == field.size()) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        const string key = field.substr(0, equals);
        const string raw = field.substr(equals + 1);
        string lower = key;
        for (char &letter : lower) {
            letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));
        }
        if (lower != key || parsed.values.count(key) != 0) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        parsed.values[key] = raw;
    }
    parsed.ok = true;
    return parsed;
}

string lex_integer(const string &raw, i64 low, i64 high, i64 &out) {
    size_t start = raw.empty() ? 1 : 0;
    if (!raw.empty() && raw[0] == '-') {
        start = 1;
    }
    if (start >= raw.size()) {
        return "TYPE";
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            return "TYPE";
        }
    }
    try {
        out = stoll(raw);
    } catch (const exception &) {
        return "RANGE";
    }
    if (out < low || out > high) {
        return "RANGE";
    }
    return "";
}

bool lex_check(const map<string, string> &values,
               const vector<string> &required,
               const vector<string> &optional, string &error) {
    for (const auto &entry : values) {
        bool known = false;
        for (const string &key : required) {
            if (key == entry.first) {
                known = true;
            }
        }
        for (const string &key : optional) {
            if (key == entry.first) {
                known = true;
            }
        }
        if (!known) {
            error = "ARG";
            return false;
        }
    }
    for (const string &key : required) {
        if (values.count(key) == 0) {
            error = "ARG";
            return false;
        }
    }
    return true;
}
}  // namespace engine
