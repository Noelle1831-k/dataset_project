#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

static bool ident_char(char ch, bool allowDash) {
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) {
        return true;
    }
    if (ch == '_') {
        return true;
    }
    return allowDash && ch == '-';
}

Status engine::lex_split(const string &line, vector<string> &tokens) {
    tokens.clear();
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
    return tokens.empty() ? Status::Syntax : Status::Ok;
}

Status engine::lex_command(const vector<string> &tokens, string &command) {
    if (tokens.empty() || tokens[0].empty()) {
        return Status::Syntax;
    }
    for (char ch : tokens[0]) {
        if (!isalpha(static_cast<unsigned char>(ch)) || !isupper(static_cast<unsigned char>(ch))) {
            return Status::Syntax;
        }
    }
    command = tokens[0];
    return Status::Ok;
}

Status engine::lex_parse_int(const string &raw, i64 low, i64 high, i64 &value) {
    if (raw.empty()) {
        return Status::BadArg;
    }
    if (raw.size() > 1 && raw[0] == '0') {
        return Status::BadArg;
    }
    i64 parsed = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        const i64 digit = static_cast<i64>(ch - '0');
        if (parsed > (high - digit) / 10) {
            return Status::BadArg;
        }
        parsed = parsed * 10 + digit;
    }
    if (parsed < low || parsed > high) {
        return Status::BadArg;
    }
    value = parsed;
    return Status::Ok;
}

Status engine::lex_fields(const vector<string> &tokens, const set<string> &allowed,
                          FieldMap &fields) {
    fields.clear();
    for (const string &token : tokens) {
        const size_t pos = token.find('=');
        if (pos == string::npos || token.find('=', pos + 1) != string::npos) {
            return Status::Syntax;
        }
        const string key = token.substr(0, pos);
        const string value = token.substr(pos + 1);
        if (key.empty() || value.empty() || allowed.count(key) == 0 ||
            fields.count(key) != 0) {
            return Status::Syntax;
        }
        fields[key] = value;
    }
    return Status::Ok;
}

Status engine::lex_require(const FieldMap &fields, initializer_list<const char *> required) {
    for (const char *key : required) {
        if (fields.count(key) == 0) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

Status engine::lex_ident(const string &raw, size_t maxLen, bool allowDash, string &value) {
    if (raw.empty() || raw.size() > maxLen) {
        return Status::Syntax;
    }
    for (char ch : raw) {
        if (!ident_char(ch, allowDash)) {
            return Status::Syntax;
        }
    }
    value = raw;
    return Status::Ok;
}
