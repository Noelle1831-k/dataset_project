#include "common.hpp"
using namespace std;
using namespace engine;

ParseResult engine::lex_parse(const string &line) {
    ParseResult result;
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) first++;
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) last--;
    if (first == last) {
        result.blank = true;
        return result;
    }
    vector<string> fields;
    size_t position = first;
    while (position < last) {
        while (position < last && isspace(static_cast<unsigned char>(line[position]))) position++;
        size_t start = position;
        while (position < last && !isspace(static_cast<unsigned char>(line[position]))) position++;
        if (start < position) fields.push_back(line.substr(start, position - start));
    }
    result.command = fields[0];
    for (char &ch : result.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t index = 0; index < result.command.size(); index++) {
        if (!isalpha(static_cast<unsigned char>(result.command[index]))) {
            result.error = "SYNTAX";
            return result;
        }
    }
    if (fields.size() - 1 > 8) {
        result.error = "SYNTAX";
        return result;
    }
    for (size_t index = 1; index < fields.size(); index++) {
        string field = fields[index];
        size_t equal = field.find('=');
        if (equal == string::npos || field.find('=', equal + 1) != string::npos) {
            result.error = "SYNTAX";
            return result;
        }
        string key = field.substr(0, equal);
        string value = field.substr(equal + 1);
        bool key_ok = !key.empty() && key.size() <= 24;
        for (size_t pos = 0; key_ok && pos < key.size(); pos++) {
            unsigned char ch = static_cast<unsigned char>(key[pos]);
            if (!isalnum(ch) && ch != '_') key_ok = false;
        }
        if (!key_ok || value.empty() || value.size() > 40 || result.tokens.count(key)) {
            result.error = "SYNTAX";
            return result;
        }
        result.tokens[key] = value;
    }
    return result;
}

i64 engine::lex_uint(const Tokens &tokens, const string &key, i64 minimum, i64 maximum) {
    auto found = tokens.find(key);
    if (found == tokens.end()) throw LexError{key};
    const string &raw = found->second;
    size_t start = (!raw.empty() && raw[0] == '+') ? 1 : 0;
    if (start == raw.size()) throw LexError{key};
    for (size_t index = start; index < raw.size(); index++) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) throw LexError{key};
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (...) {
        throw LexError{key};
    }
    if (value < minimum || value > maximum) throw LexError{key};
    return value;
}

i64 engine::lex_uint(const Tokens &tokens, const string &key, i64 minimum, i64 maximum, i64 fallback) {
    if (tokens.find(key) == tokens.end()) return fallback;
    return lex_uint(tokens, key, minimum, maximum);
}

bool engine::lex_allowed(const Tokens &tokens, initializer_list<const char *> allowed) {
    for (const auto &entry : tokens) {
        bool hit = false;
        for (const char *name : allowed) {
            if (entry.first == name) hit = true;
        }
        if (!hit) return false;
    }
    return true;
}
