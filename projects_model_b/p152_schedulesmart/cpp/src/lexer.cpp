#include "common.hpp"

using namespace std;
using namespace engine;

static bool ascii_digit(char value) {
    return value >= '0' && value <= '9';
}

bool engine::parse_nonneg(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty()) {
        return false;
    }
    i64 parsed = 0;
    for (size_t index = 0; index < text.size(); ++index) {
        if (!ascii_digit(text[index])) {
            return false;
        }
        i64 digit = static_cast<i64>(text[index] - '0');
        if (parsed > (numeric_limits<i64>::max() - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool engine::lex_line(const string &line, Args &out, string &error) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    out.command.clear();
    out.values.clear();
    if (parts.empty()) {
        error = "EMPTY";
        return false;
    }
    out.command = parts[0];
    for (size_t index = 0; index < out.command.size(); ++index) {
        if (out.command[index] >= 'a' && out.command[index] <= 'z') {
            out.command[index] = static_cast<char>(out.command[index] - 32);
        }
    }
    if (parts.size() > 25) {
        error = "BAD_ARG";
        return false;
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &piece = parts[index];
        size_t equals = piece.find('=');
        if (equals == string::npos || equals == 0 || equals != piece.rfind('=') ||
            equals + 1 == piece.size()) {
            error = "BAD_ARG";
            return false;
        }
        string key = piece.substr(0, equals);
        for (size_t pos = 0; pos < key.size(); ++pos) {
            if (key[pos] >= 'A' && key[pos] <= 'Z') {
                key[pos] = static_cast<char>(key[pos] + 32);
            }
        }
        if (out.values.count(key) != 0) {
            error = "BAD_ARG";
            return false;
        }
        out.values[key] = piece.substr(equals + 1);
    }
    return true;
}

bool engine::decode_int(const map<string, string> &args, const string &key,
                        bool required, i64 fallback, i64 low, i64 high,
                        i64 &value) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            return false;
        }
        value = fallback;
        return true;
    }
    return parse_nonneg(found->second, low, high, value);
}

bool engine::only_keys(const map<string, string> &args,
                       const set<string> &allowed) {
    for (const auto &entry : args) {
        if (allowed.count(entry.first) == 0) {
            return false;
        }
    }
    return true;
}
