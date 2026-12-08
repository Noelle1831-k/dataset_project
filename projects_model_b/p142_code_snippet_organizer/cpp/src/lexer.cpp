#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool lex_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

} // namespace

namespace engine {

std::vector<std::string> lex_split(const std::string &line) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (lex_space(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool lex_word(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!letter && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_verb(const std::vector<std::string> &tokens, std::string &verb) {
    if (tokens.empty()) {
        return false;
    }
    if (!lex_word(tokens[0])) {
        return false;
    }
    verb = tokens[0];
    for (size_t index = 0; index < verb.size(); ++index) {
        char ch = verb[index];
        if (ch >= 'a' && ch <= 'z') {
            verb[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return true;
}

bool lex_pairs(const std::vector<std::string> &tokens, std::map<std::string, std::string> &fields) {
    fields.clear();
    for (const string &token : tokens) {
        size_t mark = token.find('=');
        if (mark == string::npos) {
            return false;
        }
        if (token.find('=', mark + 1) != string::npos) {
            return false;
        }
        string key = token.substr(0, mark);
        string value = token.substr(mark + 1);
        if (!lex_word(key) || value.empty()) {
            return false;
        }
        if (fields.count(key) > 0) {
            return false;
        }
        fields[key] = value;
    }
    return true;
}

bool lex_int(const std::string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    if (static_cast<int>(text.size() - start) > 9) {
        return false;
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool lex_keys(const std::map<std::string, std::string> &fields, const std::vector<std::string> &allowed,
              const std::vector<std::string> &required) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return false;
        }
    }
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            return false;
        }
    }
    return true;
}

} // namespace engine
