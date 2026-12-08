#include "common.hpp"

namespace engine {

using namespace std;

string lex_trim(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isspace(static_cast<unsigned char>(text[begin])) != 0) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

ParsedLine lex_split(const string &line) {
    ParsedLine parsed;
    parsed.empty = false;
    parsed.bad_syntax = false;
    string trimmed = lex_trim(line);
    if (trimmed.empty()) {
        parsed.empty = true;
        return parsed;
    }
    vector<string> tokens;
    size_t index = 0;
    while (index < trimmed.size()) {
        while (index < trimmed.size() &&
               isspace(static_cast<unsigned char>(trimmed[index])) != 0) {
            index += 1;
        }
        size_t start = index;
        while (index < trimmed.size() &&
               isspace(static_cast<unsigned char>(trimmed[index])) == 0) {
            index += 1;
        }
        if (index > start) {
            tokens.push_back(trimmed.substr(start, index - start));
        }
    }
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        char ch = command[i];
        if (ch >= 'a' && ch <= 'z') {
            command[i] = static_cast<char>(ch - 32);
        }
    }
    for (size_t i = 0; i < command.size(); i += 1) {
        char ch = command[i];
        if (ch < 'A' || ch > 'Z') {
            parsed.bad_syntax = true;
        }
    }
    parsed.command = command;
    if (parsed.bad_syntax) {
        return parsed;
    }
    for (size_t i = 1; i < tokens.size(); i += 1) {
        size_t eq = tokens[i].find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == tokens[i].size()) {
            parsed.bad_syntax = true;
            parsed.args.clear();
            return parsed;
        }
        string key = tokens[i].substr(0, eq);
        string value = tokens[i].substr(eq + 1);
        if (parsed.args.count(key) != 0) {
            parsed.bad_syntax = true;
            parsed.args.clear();
            return parsed;
        }
        parsed.args[key] = value;
    }
    return parsed;
}

bool lex_parse_int(const string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= raw.size()) {
        return false;
    }
    i64 value = 0;
    for (size_t i = pos; i < raw.size(); i += 1) {
        char ch = raw[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low) {
        return false;
    }
    out = value;
    return true;
}

bool lex_exactly(const Args &args, const vector<string> &required,
                 const vector<string> &optional) {
    for (size_t i = 0; i < required.size(); i += 1) {
        if (args.count(required[i]) == 0) {
            return false;
        }
    }
    for (const auto &entry : args) {
        bool allowed = false;
        for (size_t i = 0; i < required.size(); i += 1) {
            if (required[i] == entry.first) {
                allowed = true;
            }
        }
        for (size_t i = 0; i < optional.size(); i += 1) {
            if (optional[i] == entry.first) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
