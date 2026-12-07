#include "common.hpp"

namespace engine {

bool Fields::has(const string &key) const {
    return kv.find(key) != kv.end();
}

string Fields::get(const string &key) const {
    auto it = kv.find(key);
    if (it == kv.end()) {
        return string();
    }
    return it->second;
}

ParseResult parse_line(const string &line) {
    ParseResult result;
    vector<string> tokens;
    std::istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        return result;
    }
    string command = tokens[0];
    for (std::size_t i = 0; i < command.size(); ++i) {
        command[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[i])));
        if (!std::isalpha(static_cast<unsigned char>(command[i]))) {
            return result;
        }
    }
    for (std::size_t i = 1; i < tokens.size(); ++i) {
        std::size_t eq = tokens[i].find('=');
        if (eq == string::npos || tokens[i].find('=', eq + 1) != string::npos) {
            return result;
        }
        string key = tokens[i].substr(0, eq);
        string raw = tokens[i].substr(eq + 1);
        for (std::size_t k = 0; k < key.size(); ++k) {
            key[k] = static_cast<char>(std::tolower(static_cast<unsigned char>(key[k])));
        }
        if (key.empty() || raw.empty() || result.fields.has(key)) {
            return result;
        }
        result.fields.kv[key] = raw;
    }
    result.command = command;
    result.ok = true;
    return result;
}

bool decode_int(const string &raw, i64 &out) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        start = 1;
    }
    if (start >= raw.size()) {
        return false;
    }
    i64 value = 0;
    for (std::size_t i = start; i < raw.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(raw[i]))) {
            return false;
        }
        value = value * 10 + (raw[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

bool decode_word(const string &raw, std::size_t limit, string &out) {
    if (raw.empty() || raw.size() > limit) {
        return false;
    }
    for (std::size_t i = 0; i < raw.size(); ++i) {
        char ch = raw[i];
        bool plain = std::isalnum(static_cast<unsigned char>(ch)) != 0;
        bool dotted = ch == '_' || ch == '.' || ch == ':' || ch == '-';
        if (!plain && !dotted) {
            return false;
        }
    }
    out = raw;
    return true;
}

bool decode_upper(const string &raw, const vector<string> &choices, string &out) {
    if (raw.empty() || raw.size() > 8) {
        return false;
    }
    string value = raw;
    for (std::size_t i = 0; i < value.size(); ++i) {
        value[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(value[i])));
    }
    for (std::size_t i = 0; i < choices.size(); ++i) {
        if (choices[i] == value) {
            out = value;
            return true;
        }
    }
    return false;
}

}  // namespace engine
