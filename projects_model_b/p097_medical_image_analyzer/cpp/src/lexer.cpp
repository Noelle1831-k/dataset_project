#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool ascii_alnum(char ch) {
    return ascii_digit(ch) || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}
}  // namespace

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    istringstream input(line);
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lex_decode_id(const string &text, string &out) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    if (!ascii_alnum(text.front())) {
        return false;
    }
    for (char ch : text) {
        if (!(ascii_alnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    out = text;
    return true;
}

bool engine::lex_decode_uint(const string &text, i64 &out) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        if (!ascii_digit(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = value;
    return true;
}

bool engine::lex_parse_fields(const vector<string> &tokens, size_t start,
                              Fields &out) {
    out.clear();
    for (size_t index = start; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        size_t cut = token.find('=');
        if (cut == string::npos || cut == 0 || cut + 1 >= token.size()) {
            return false;
        }
        string key = token.substr(0, cut);
        string value = token.substr(cut + 1);
        if (out.find(key) != out.end()) {
            return false;
        }
        out[key] = value;
    }
    return true;
}

bool engine::lex_only_keys(const Fields &fields,
                           const vector<string> &required,
                           const vector<string> &optional) {
    set<string> allowed;
    for (const string &key : required) {
        allowed.insert(key);
    }
    for (const string &key : optional) {
        allowed.insert(key);
    }
    for (const auto &entry : fields) {
        if (allowed.find(entry.first) == allowed.end()) {
            return false;
        }
    }
    for (const string &key : required) {
        if (fields.find(key) == fields.end()) {
            return false;
        }
    }
    return true;
}
