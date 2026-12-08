#include "common.hpp"

namespace engine {

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_id_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (is_digit(ch) || ch == '_' || ch == '-') {
        return true;
    }
    return false;
}

}  // namespace

Status lex_tokenize(const std::string& line, std::vector<std::string>& tokens) {
    tokens.clear();
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && is_space(line[pos])) {
            ++pos;
        }
        std::size_t start = pos;
        while (pos < line.size() && !is_space(line[pos])) {
            ++pos;
        }
        if (pos > start) {
            tokens.push_back(line.substr(start, pos - start));
        }
    }
    return Status::Ok;
}

Status lex_split_kv(const std::string& raw, std::string& key, std::string& value) {
    std::size_t at = raw.find('=');
    if (at == std::string::npos) {
        return Status::Syntax;
    }
    key.clear();
    for (std::size_t i = 0; i < at; ++i) {
        key.push_back(static_cast<char>(std::tolower(raw[i])));
    }
    value = raw.substr(at + 1);
    if (key.empty() || value.empty()) {
        return Status::Syntax;
    }
    return Status::Ok;
}

Status lex_parse_args(const std::vector<std::string>& tokens,
                      const std::vector<std::string>& required,
                      std::map<std::string, std::string>& out) {
    out.clear();
    for (const std::string& raw : tokens) {
        std::string key;
        std::string value;
        if (lex_split_kv(raw, key, value) != Status::Ok) {
            return Status::Syntax;
        }
        bool allowed = std::find(required.begin(), required.end(), key) != required.end();
        if (!allowed || out.find(key) != out.end()) {
            return Status::Syntax;
        }
        out[key] = value;
    }
    for (const std::string& key : required) {
        if (out.find(key) == out.end()) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

Status lex_decode_int(const std::string& raw, i64 low, i64 high, i64& out) {
    std::size_t pos = 0;
    i64 sign = 1;
    if (pos < raw.size() && raw[pos] == '-') {
        sign = -1;
        ++pos;
    }
    if (pos >= raw.size()) {
        return Status::BadArg;
    }
    i64 magnitude = 0;
    for (; pos < raw.size(); ++pos) {
        if (!is_digit(raw[pos])) {
            return Status::BadArg;
        }
        magnitude = magnitude * 10 + (raw[pos] - '0');
        if (magnitude > 1000000000000LL) {
            return Status::BadArg;
        }
    }
    i64 value = sign * magnitude;
    if (value < low || value > high) {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

Status lex_decode_id(const std::string& raw, std::string& out) {
    if (raw.empty() || raw.size() > 12) {
        return Status::BadArg;
    }
    for (char ch : raw) {
        if (!is_id_char(ch)) {
            return Status::BadArg;
        }
    }
    out = raw;
    return Status::Ok;
}

}  // namespace engine
