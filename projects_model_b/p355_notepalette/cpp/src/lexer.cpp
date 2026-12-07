#include "common.hpp"

#include <cctype>

namespace engine {
using namespace std;

bool tokenize_line(const string& line, string& verb, Options& opts) {
    istringstream input(line);
    string item;
    if (!(input >> item)) return false;
    verb.clear();
    for (char ch : item) verb.push_back(static_cast<char>(toupper(ch)));
    opts.clear();
    while (input >> item) {
        const size_t at = item.find('=');
        if (at == string::npos || at == 0 || at + 1 == item.size()) throw LexError("equals");
        const string key = item.substr(0, at);
        const string value = item.substr(at + 1);
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch))) throw LexError("key");
        }
        if (opts.count(key) != 0) throw LexError("duplicate");
        opts[key] = value;
    }
    return true;
}

i64 parse_uint(const string& text, i64 low, i64 high) {
    if (text.empty()) throw LexError("uint");
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw LexError("uint");
    }
    i64 value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > high) throw LexError("bounds");
    }
    if (value < low) throw LexError("bounds");
    return value;
}

string parse_hex(const string& text) {
    if (text.size() != 6) throw LexError("hex");
    string upper;
    for (char ch : text) {
        if (!isxdigit(static_cast<unsigned char>(ch))) throw LexError("hex");
        upper.push_back(static_cast<char>(toupper(ch)));
    }
    return upper;
}

string parse_enum(const string& text, const vector<string>& allowed) {
    if (find(allowed.begin(), allowed.end(), text) == allowed.end()) throw LexError("enum");
    return text;
}

void check_keys(const Options& opts, const vector<string>& required,
                const vector<string>& optional) {
    for (const auto& entry : opts) {
        const bool needed = find(required.begin(), required.end(), entry.first) != required.end();
        const bool extra = find(optional.begin(), optional.end(), entry.first) != optional.end();
        if (!needed && !extra) throw LexError("key");
    }
    for (const string& key : required) {
        if (opts.count(key) == 0) throw LexError("missing");
    }
}

string parse_word(const string& text, size_t maximum) {
    if (text.empty() || text.size() > maximum) throw LexError("word");
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw LexError("word");
        }
    }
    return text;
}
}
