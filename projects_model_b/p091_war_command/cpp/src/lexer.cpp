// Strict tokenizer, bounded integer decoder, and command argument validation.
#include "common.hpp"

namespace engine {
using namespace std;

string lower_ascii(const string &text) {
    string result = text;
    for (char &ch : result) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return result;
}

Outcome outcome_ok(vector<string> lines) {
    Outcome result;
    result.ok = true;
    result.lines = std::move(lines);
    return result;
}

Outcome outcome_error(const string &code) {
    Outcome result;
    result.ok = false;
    result.lines.push_back("ERR " + code);
    return result;
}

Parsed lex_parse_line(const string &raw) {
    Parsed parsed;
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        end -= 1;
    }
    if (begin >= end) {
        return parsed;
    }
    parsed.present = true;
    vector<string> tokens;
    size_t index = begin;
    while (index < end) {
        while (index < end && isspace(static_cast<unsigned char>(raw[index]))) {
            index += 1;
        }
        size_t start = index;
        while (index < end && !isspace(static_cast<unsigned char>(raw[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(raw.substr(start, index - start));
        }
    }
    parsed.command = lower_ascii(tokens[0]);
    transform(parsed.command.begin(), parsed.command.end(), parsed.command.begin(),
              [](char ch) { return static_cast<char>(toupper(static_cast<unsigned char>(ch))); });
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        return parsed;
    }
    for (size_t pos = 1; pos < tokens.size(); pos += 1) {
        const string &token = tokens[pos];
        size_t equal = token.find('=');
        if (equal == string::npos || token.find('=', equal + 1) != string::npos) {
            parsed.error = "SYNTAX";
            parsed.args.clear();
            return parsed;
        }
        string key = lower_ascii(token.substr(0, equal));
        string value = token.substr(equal + 1);
        if (key.empty() || value.empty() || parsed.args.count(key) != 0) {
            parsed.error = "SYNTAX";
            parsed.args.clear();
            return parsed;
        }
        parsed.args[key] = value;
    }
    return parsed;
}

bool lex_parse_int(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos += 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    i64 parsed = 0;
    for (; pos < text.size(); pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (parsed > (numeric_limits<i64>::max() - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool lex_valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_sector(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string lex_require_keys(const Parsed &parsed, const vector<string> &required,
                        const vector<string> &optional) {
    set<string> allowed(required.begin(), required.end());
    for (const string &key : optional) {
        allowed.insert(key);
    }
    for (const auto &entry : parsed.args) {
        if (allowed.count(entry.first) == 0) {
            return "SYNTAX";
        }
    }
    for (const string &key : required) {
        if (parsed.args.count(key) == 0) {
            return "SYNTAX";
        }
    }
    return "";
}
}  // namespace engine
