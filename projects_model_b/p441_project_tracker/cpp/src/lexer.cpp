#include "common.hpp"

using namespace std;
using namespace engine;

Parsed engine::lex_line(const string &line) {
    Parsed parsed;
    vector<string> tokens;
    string token;
    size_t start = 0;
    while (start < line.size()) {
        while (start < line.size() && isspace(static_cast<unsigned char>(line[start]))) {
            ++start;
        }
        size_t end = start;
        while (end < line.size() && !isspace(static_cast<unsigned char>(line[end]))) {
            ++end;
        }
        if (start < end) {
            tokens.push_back(line.substr(start, end - start));
        }
        start = end;
    }
    if (tokens.empty()) {
        parsed.blank = true;
        return parsed;
    }
    parsed.verb = tokens[0];
    for (char &ch : parsed.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &item = tokens[index];
        size_t eq = item.find('=');
        if (eq == string::npos) {
            parsed.args.clear();
            parsed.error = "SYNTAX";
            return parsed;
        }
        string key = item.substr(0, eq);
        string value = item.substr(eq + 1);
        if (key.empty() || value.empty()) {
            parsed.args.clear();
            parsed.error = "ARG_MISSING";
            return parsed;
        }
        if (item.size() > 64) {
            parsed.args.clear();
            parsed.error = "ARG_TOO_LONG";
            return parsed;
        }
        if (parsed.args.count(key) > 0) {
            parsed.args.clear();
            parsed.error = "ARG_DUPLICATE";
            return parsed;
        }
        parsed.args[key] = value;
    }
    return parsed;
}

bool engine::parse_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        ++pos;
    }
    if (pos >= text.size()) {
        return false;
    }
    i64 value = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        if (value <= 1000000000000000LL) {
            value = value * 10 + (ch - '0');
        }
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

bool engine::parse_word(const string &text, size_t max_len, string &out) {
    if (text.empty() || text.size() > max_len) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = text;
    return true;
}

string engine::require_keys(const map<string, string> &args,
                            const vector<string> &required,
                            const vector<string> &optional) {
    for (const auto &entry : args) {
        bool allowed = false;
        for (const string &key : required) {
            if (key == entry.first) {
                allowed = true;
                break;
            }
        }
        for (const string &key : optional) {
            if (key == entry.first) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return "ARG_UNKNOWN";
        }
    }
    for (const string &key : required) {
        if (args.count(key) == 0) {
            return "ARG_MISSING";
        }
    }
    return "";
}
