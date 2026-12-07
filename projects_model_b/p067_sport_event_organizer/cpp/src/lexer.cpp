#include "common.hpp"

namespace engine {

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

char to_upper(char ch) {
    return (ch >= 'a' && ch <= 'z') ? static_cast<char>(ch - 32) : ch;
}

char to_lower(char ch) {
    return (ch >= 'A' && ch <= 'Z') ? static_cast<char>(ch + 32) : ch;
}

bool id_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

}  // namespace

bool split_tokens(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (is_space(ch)) {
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
    return !tokens.empty();
}

bool parse_command(const std::vector<std::string> &tokens, std::string &command,
                   std::map<std::string, std::string> &pairs) {
    pairs.clear();
    if (tokens.empty()) {
        return false;
    }
    command.clear();
    for (char ch : tokens[0]) {
        command.push_back(to_upper(ch));
    }
    for (std::size_t i = 1; i < tokens.size(); ++i) {
        const std::string &token = tokens[i];
        const std::size_t eq = token.find('=');
        if (eq == std::string::npos) {
            return false;
        }
        std::string key;
        for (char ch : token.substr(0, eq)) {
            key.push_back(to_lower(ch));
        }
        if (key.empty() || pairs.find(key) != pairs.end()) {
            return false;
        }
        pairs[key] = token.substr(eq + 1);
    }
    return true;
}

bool decode_id(const std::string &raw, i64 limit, std::string &out) {
    if (raw.empty() || static_cast<i64>(raw.size()) > limit) {
        return false;
    }
    if (raw[0] < 'A' || raw[0] > 'Z') {
        return false;
    }
    for (char ch : raw) {
        if (!id_char(ch)) {
            return false;
        }
    }
    out = raw;
    return true;
}

bool decode_int(const std::string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    i64 value = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool decode_enum(const std::string &raw, const std::vector<std::string> &allowed,
                 std::string &out) {
    if (raw.empty()) {
        return false;
    }
    std::string upper;
    for (char ch : raw) {
        upper.push_back(to_upper(ch));
    }
    for (const std::string &candidate : allowed) {
        if (candidate == upper) {
            out = upper;
            return true;
        }
    }
    return false;
}

bool keys_ok(const std::map<std::string, std::string> &pairs,
             const std::vector<std::string> &allowed,
             const std::vector<std::string> &required) {
    for (const std::string &key : required) {
        if (pairs.find(key) == pairs.end()) {
            return false;
        }
    }
    for (const auto &entry : pairs) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
