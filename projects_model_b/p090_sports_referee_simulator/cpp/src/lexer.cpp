#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool is_space_char(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v';
}

bool is_key_start(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_key_part(char c) {
    return is_key_start(c) || (c >= '0' && c <= '9') || c == '_';
}

bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

bool is_int_token(const string &token) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (!is_digit(token[i])) {
            return false;
        }
    }
    return true;
}

bool is_team_token(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        char c = token[i];
        if (!is_key_part(c) || (c >= 'A' && c <= 'Z') || c == '_') {
            return false;
        }
    }
    return true;
}

bool has_key(const map<string, string> &fields, const string &key) {
    return fields.find(key) != fields.end();
}

}  // namespace

bool engine::lex_split(const string &raw, string &word, vector<string> &tokens) {
    tokens.clear();
    word.clear();
    vector<string> parts;
    size_t i = 0;
    while (i < raw.size()) {
        while (i < raw.size() && is_space_char(raw[i])) {
            ++i;
        }
        if (i >= raw.size()) {
            break;
        }
        size_t start = i;
        while (i < raw.size() && !is_space_char(raw[i])) {
            ++i;
        }
        parts.push_back(raw.substr(start, i - start));
    }
    if (parts.empty()) {
        return false;
    }
    word = parts[0];
    for (size_t k = 0; k < word.size(); ++k) {
        char c = word[k];
        if (c >= 'a' && c <= 'z') {
            word[k] = static_cast<char>(c - 'a' + 'A');
        }
    }
    tokens.assign(parts.begin() + 1, parts.end());
    return true;
}

bool engine::lex_pairs(const vector<string> &tokens, const vector<string> &allowed,
                       map<string, string> &fields, string &code) {
    fields.clear();
    for (size_t i = 0; i < tokens.size(); ++i) {
        const string &token = tokens[i];
        size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 >= token.size()) {
            code = "SYNTAX";
            return false;
        }
        string key = token.substr(0, eq);
        if (!is_key_start(key[0])) {
            code = "SYNTAX";
            return false;
        }
        for (size_t k = 1; k < key.size(); ++k) {
            if (!is_key_part(key[k])) {
                code = "SYNTAX";
                return false;
            }
        }
        string value = token.substr(eq + 1);
        for (size_t k = 0; k < value.size(); ++k) {
            if (is_space_char(value[k])) {
                code = "SYNTAX";
                return false;
            }
        }
        for (size_t k = 0; k < key.size(); ++k) {
            if (key[k] >= 'A' && key[k] <= 'Z') {
                key[k] = static_cast<char>(key[k] - 'A' + 'a');
            }
        }
        bool permitted = false;
        for (size_t k = 0; k < allowed.size(); ++k) {
            if (allowed[k] == key) {
                permitted = true;
                break;
            }
        }
        if (!permitted) {
            code = "UNKNOWN";
            return false;
        }
        if (has_key(fields, key)) {
            code = "DUP";
            return false;
        }
        fields[key] = value;
    }
    return true;
}

bool engine::lex_int(const map<string, string> &fields, const string &key,
                     i64 low, i64 high, i64 &out, string &code) {
    if (!has_key(fields, key)) {
        code = "ARG";
        return false;
    }
    const string token = fields.at(key);
    if (!is_int_token(token)) {
        code = "ARG";
        return false;
    }
    i64 value = 0;
    for (size_t i = 0; i < token.size(); ++i) {
        value = value * 10 + (token[i] - '0');
    }
    if (value < low || value > high) {
        code = "RANGE";
        return false;
    }
    out = value;
    return true;
}

bool engine::lex_team(const map<string, string> &fields, const string &key,
                      string &out, string &code) {
    if (!has_key(fields, key)) {
        code = "ARG";
        return false;
    }
    const string token = fields.at(key);
    if (!is_team_token(token)) {
        code = "ARG";
        return false;
    }
    out = token;
    return true;
}

bool engine::lex_choice(const map<string, string> &fields, const string &key,
                        const vector<string> &choices, string &out, string &code) {
    if (!has_key(fields, key)) {
        code = "ARG";
        return false;
    }
    string token = fields.at(key);
    for (size_t i = 0; i < token.size(); ++i) {
        char c = token[i];
        if (c >= 'a' && c <= 'z') {
            token[i] = static_cast<char>(c - 'a' + 'A');
        }
    }
    for (size_t i = 0; i < choices.size(); ++i) {
        if (choices[i] == token) {
            out = token;
            return true;
        }
    }
    code = "ARG";
    return false;
}
