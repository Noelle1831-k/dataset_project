#include "../src/common.hpp"

using namespace std;
using namespace engine;

bool engine::is_int_text(const string& text) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

i64 engine::parse_int(const string& text, i64 low, i64 high) {
    if (!is_int_text(text)) {
        fail("TYPE");
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception&) {
        fail("RANGE");
    }
    if (value < low || value > high) {
        fail("RANGE");
    }
    return value;
}

static bool valid_key(const string& key) {
    if (key.empty() || key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (char ch : key) {
        bool letter = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool ascii_alpha(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
            return false;
        }
    }
    return true;
}

Tokens engine::tokenize_line(const string& line) {
    istringstream stream(line);
    string first;
    if (!(stream >> first) || !ascii_alpha(first)) {
        fail("SYNTAX");
    }
    Tokens tokens;
    tokens.command = first;
    for (char& ch : tokens.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    string field;
    while (stream >> field) {
        size_t split = field.find('=');
        if (split == string::npos || field.find('=', split + 1) != string::npos) {
            fail("SYNTAX");
        }
        string key = field.substr(0, split);
        string value = field.substr(split + 1);
        if (!valid_key(key) || value.empty()) {
            fail("SYNTAX");
        }
        if (tokens.values.find(key) != tokens.values.end()) {
            fail("ARG");
        }
        tokens.values[key] = value;
    }
    return tokens;
}

void engine::require_keys(const Tokens& tokens,
                          const vector<string>& required,
                          const vector<string>& optional) {
    set<string> allowed;
    for (const string& key : required) {
        allowed.insert(key);
    }
    for (const string& key : optional) {
        allowed.insert(key);
    }
    for (const auto& item : tokens.values) {
        if (allowed.find(item.first) == allowed.end()) {
            fail("ARG");
        }
    }
    for (const string& key : required) {
        if (!tokens.has(key)) {
            fail("ARG");
        }
    }
}

i64 engine::int_field(const Tokens& tokens, const string& key,
                      i64 low, i64 high) {
    if (!tokens.has(key)) {
        fail("ARG");
    }
    return parse_int(tokens.values.at(key), low, high);
}
