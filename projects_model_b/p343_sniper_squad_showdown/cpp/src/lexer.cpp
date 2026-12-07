#include "common.hpp"

namespace engine {

bool Fields::has(const std::string &key) const {
    return values.find(key) != values.end();
}

const std::string *Fields::find(const std::string &key) const {
    std::map<std::string, std::string>::const_iterator it = values.find(key);
    if (it == values.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Fields::only(const std::vector<std::string> &allowed) const {
    for (const auto &pair : values) {
        bool known = false;
        for (const std::string &key : allowed) {
            if (key == pair.first) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (const char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
            ch == '\v' || ch == '\f') {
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

bool decodeFields(const std::vector<std::string> &tokens, Fields &out) {
    out.values.clear();
    for (const std::string &token : tokens) {
        const size_t at = token.find('=');
        if (at == std::string::npos || at == 0 || at + 1 >= token.size()) {
            return false;
        }
        const std::string key = token.substr(0, at);
        const std::string value = token.substr(at + 1);
        if (out.values.find(key) != out.values.end()) {
            return false;
        }
        out.values[key] = value;
    }
    return true;
}

bool isIdentifier(const std::string &value) {
    if (value.size() < ID_MIN_LEN || value.size() > ID_MAX_LEN) {
        return false;
    }
    for (const char ch : value) {
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool upper = ch >= 'A' && ch <= 'Z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parseI64(const std::string &text, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t cursor = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        cursor = 1;
    }
    if (cursor >= text.size()) {
        return false;
    }
    i64 magnitude = 0;
    for (; cursor < text.size(); ++cursor) {
        const char ch = text[cursor];
        if (ch < '0' || ch > '9') {
            return false;
        }
        const i64 digit = static_cast<i64>(ch - '0');
        if (magnitude > (LLONG_MAX - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }
    out = negative ? -magnitude : magnitude;
    return true;
}

bool boundedI64(const std::string &text, i64 low, i64 high, i64 &out) {
    i64 value = 0;
    if (!parseI64(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

std::string toUpperAscii(std::string value) {
    for (char &ch : value) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return value;
}

std::string toLowerAscii(std::string value) {
    for (char &ch : value) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return value;
}

std::string formatI64(i64 value) {
    return std::to_string(value);
}

}  // namespace engine
