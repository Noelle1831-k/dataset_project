#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool is_name_char(char ch) {
    return is_letter(ch) || is_digit(ch) || ch == '_' || ch == '-';
}

bool is_key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || is_digit(ch) || ch == '_';
}

}  // namespace

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && is_space(line[pos])) {
            pos += 1;
        }
        size_t start = pos;
        while (pos < line.size() && !is_space(line[pos])) {
            pos += 1;
        }
        if (pos > start) {
            tokens.push_back(line.substr(start, pos - start));
        }
    }
    return tokens;
}

pair<string, vector<string>> engine::lex_split(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw Err("ERR SYNTAX");
    }
    string verb;
    for (char ch : tokens[0]) {
        if (!is_letter(ch)) {
            throw Err("ERR SYNTAX");
        }
        verb.push_back(static_cast<char>(ch >= 'a' && ch <= 'z' ? ch - 32 : ch));
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    return make_pair(verb, args);
}

Fields engine::lex_fields(const vector<string> &tokens) {
    Fields fields;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos) {
            throw Err("ERR SYNTAX");
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (key.empty()) {
            throw Err("ERR SYNTAX");
        }
        for (char ch : key) {
            if (!is_key_char(ch)) {
                throw Err("ERR SYNTAX");
            }
        }
        if (fields.count(key) != 0) {
            throw Err("ERR BAD_ARG");
        }
        if (value.empty()) {
            throw Err("ERR BAD_ARG");
        }
        fields[key] = value;
    }
    return fields;
}

void engine::lex_require(const Fields &fields, const vector<string> &required) {
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            throw Err("ERR BAD_ARG");
        }
    }
    for (const auto &entry : fields) {
        if (find(required.begin(), required.end(), entry.first) == required.end()) {
            throw Err("ERR BAD_ARG");
        }
    }
}

i64 engine::lex_int(const string &raw, i64 low, i64 high, const string &name) {
    (void)name;
    string text = raw;
    size_t pos = 0;
    bool negative = false;
    if (!text.empty() && text[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= text.size()) {
        throw Err("ERR BAD_ARG");
    }
    for (size_t index = pos; index < text.size(); index += 1) {
        if (!is_digit(text[index])) {
            throw Err("ERR BAD_ARG");
        }
    }
    string body = text.substr(pos);
    if (body.size() > 1 && body[0] == '0') {
        throw Err("ERR BAD_ARG");
    }
    if (body.size() > 12) {
        throw Err("ERR BAD_ARG");
    }
    i64 value = 0;
    for (char ch : body) {
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Err("ERR BAD_ARG");
    }
    return value;
}

string engine::lex_name(const string &raw, const string &name) {
    (void)name;
    if (raw.empty() || raw.size() > static_cast<size_t>(kNameLen)) {
        throw Err("ERR BAD_ARG");
    }
    for (char ch : raw) {
        if (!is_name_char(ch)) {
            throw Err("ERR BAD_ARG");
        }
    }
    return raw;
}

string engine::lex_choice(const string &raw, const vector<string> &allowed, const string &name) {
    (void)name;
    string upper;
    for (char ch : raw) {
        upper.push_back(static_cast<char>(ch >= 'a' && ch <= 'z' ? ch - 32 : ch));
    }
    if (find(allowed.begin(), allowed.end(), upper) == allowed.end()) {
        throw Err("ERR BAD_ARG");
    }
    return upper;
}
