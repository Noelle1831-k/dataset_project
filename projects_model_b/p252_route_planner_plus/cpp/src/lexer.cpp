#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    string token;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 engine::parse_uint(const string &raw, i64 low, i64 high) {
    if (raw.empty()) {
        throw CliError("BAD_ARGS");
    }
    i64 value = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            throw CliError("BAD_ARGS");
        }
        i64 digit = static_cast<i64>(ch - '0');
        if (value > (numeric_limits<i64>::max() - digit) / 10) {
            throw CliError("BAD_ARGS");
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        throw CliError("BAD_ARGS");
    }
    return value;
}

string engine::parse_identifier(const string &raw) {
    if (raw.empty() || raw.size() > 16) {
        throw CliError("BAD_ARGS");
    }
    for (char ch : raw) {
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            throw CliError("BAD_ARGS");
        }
    }
    return raw;
}

Parsed engine::partition(const vector<string> &tokens) {
    Parsed parsed;
    for (const string &token : tokens) {
        size_t mark = token.find('=');
        if (mark != string::npos) {
            if (mark == 0 || mark + 1 >= token.size() ||
                token.find('=', mark + 1) != string::npos) {
                throw CliError("SYNTAX");
            }
            string key = token.substr(0, mark);
            if (parsed.fields.count(key) != 0) {
                throw CliError("SYNTAX");
            }
            parsed.fields[key] = token.substr(mark + 1);
        } else {
            if (!parsed.fields.empty()) {
                throw CliError("SYNTAX");
            }
            parsed.positionals.push_back(token);
        }
    }
    return parsed;
}

void engine::require_fields(const map<string, string> &fields,
                            const vector<string> &required) {
    for (const auto &entry : fields) {
        if (find(required.begin(), required.end(), entry.first) == required.end()) {
            throw CliError("BAD_ARGS");
        }
    }
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            throw CliError("SYNTAX");
        }
    }
}
