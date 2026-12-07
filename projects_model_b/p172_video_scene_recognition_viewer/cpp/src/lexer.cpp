#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

FieldMap engine::lex_parse_fields(const vector<string> &tokens) {
    FieldMap fields;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 >= token.size()) {
            fields.syntax_ok = false;
            return fields;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (fields.has(key)) {
            fields.syntax_ok = false;
            return fields;
        }
        fields.values[key] = value;
    }
    return fields;
}

bool engine::lex_parse_int(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    i64 magnitude = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        i64 digit = static_cast<i64>(ch - '0');
        if (magnitude > (numeric_limits<i64>::max() - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = negative ? -magnitude : magnitude;
    return true;
}

bool engine::lex_parse_bounded(const string &text, i64 low, i64 high, i64 &value) {
    i64 parsed = 0;
    if (!lex_parse_int(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool engine::lex_valid_ident(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(upper || lower || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool engine::lex_no_extra(const FieldMap &fields, initializer_list<const char *> allowed) {
    set<string> names;
    for (const char *name : allowed) {
        names.insert(name);
    }
    for (const auto &entry : fields.values) {
        if (names.find(entry.first) == names.end()) {
            return false;
        }
    }
    return true;
}

bool engine::lex_exact_fields(const FieldMap &fields, initializer_list<const char *> allowed) {
    if (!lex_no_extra(fields, allowed)) {
        return false;
    }
    size_t expected = 0;
    for (const char *name : allowed) {
        (void)name;
        ++expected;
    }
    return fields.count() == expected;
}

string engine::lex_upper(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}
