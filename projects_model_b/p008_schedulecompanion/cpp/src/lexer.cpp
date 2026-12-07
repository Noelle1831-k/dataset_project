#include "common.hpp"

namespace engine {

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string commandOf(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return std::string();
    }
    std::string cmd = tokens[0];
    for (std::size_t i = 0; i < cmd.size(); ++i) {
        cmd[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(cmd[i])));
    }
    return cmd;
}

Decoded parseInt(const std::string &raw, i64 lo, i64 hi, const std::string &name) {
    Decoded out;
    out.ok = false;
    out.value = 0;
    if (raw.empty()) {
        out.error = "int " + name;
        return out;
    }
    i64 value = 0;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        const char ch = raw[i];
        if (ch < '0' || ch > '9') {
            out.error = "int " + name;
            return out;
        }
        const i64 digit = static_cast<i64>(ch - '0');
        if (value > (std::numeric_limits<i64>::max() - digit) / 10) {
            out.error = "range " + name;
            return out;
        }
        value = value * 10 + digit;
    }
    if (value < lo || value > hi) {
        out.error = "range " + name;
        return out;
    }
    out.ok = true;
    out.value = value;
    return out;
}

WordResult parseWord(const std::string &raw, const std::string &name, std::size_t limit) {
    WordResult out;
    out.ok = false;
    if (raw.empty() || raw.size() > limit) {
        out.error = "word " + name;
        return out;
    }
    for (std::size_t i = 0; i < raw.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(raw[i]);
        if (ch >= 128 || !std::isalnum(ch)) {
            out.error = "word " + name;
            return out;
        }
    }
    out.ok = true;
    out.value = raw;
    return out;
}

PairSet parsePairs(const std::vector<std::string> &tokens,
                   const std::vector<std::string> &allowed) {
    PairSet set;
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const std::string &token = tokens[i];
        const std::size_t at = token.find('=');
        if (at == std::string::npos) {
            set.ok = false;
            set.error = "syntax token=" + token;
            return set;
        }
        const std::string key = token.substr(0, at);
        if (std::find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            set.ok = false;
            set.error = "key " + key;
            return set;
        }
        if (set.has(key)) {
            set.ok = false;
            set.error = "dup " + key;
            return set;
        }
        set.items.push_back(std::make_pair(key, token.substr(at + 1)));
    }
    return set;
}

}  // namespace engine
