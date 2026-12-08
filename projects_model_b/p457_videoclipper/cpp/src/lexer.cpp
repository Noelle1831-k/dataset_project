#include "common.hpp"

#include <cctype>
#include <climits>

namespace engine {
namespace lex {

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool decode_i64(const std::string &token, i64 &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    const unsigned long long limit =
        negative ? static_cast<unsigned long long>(LLONG_MAX) + 1ULL
                 : static_cast<unsigned long long>(LLONG_MAX);
    unsigned long long value = 0;
    for (; index < token.size(); ++index) {
        const char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        const unsigned long long digit = static_cast<unsigned long long>(ch - '0');
        if (value > (limit - digit) / 10ULL) {
            return false;
        }
        value = value * 10ULL + digit;
    }
    if (negative) {
        out = value == limit ? LLONG_MIN : -static_cast<i64>(value);
    } else {
        out = static_cast<i64>(value);
    }
    return true;
}

bool decode_word(const std::string &token, std::string &out) {
    if (token.empty() || token.size() > kWordMax) {
        return false;
    }
    for (char ch : token) {
        const bool accepted =
            (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' || ch == '-';
        if (!accepted) {
            return false;
        }
    }
    out = token;
    return true;
}

bool is_sort_key(const std::string &token) {
    return token == "len" || token == "start" || token == "end" ||
           token == "priority" || token == "score" || token == "id";
}

bool is_order(const std::string &token) {
    return token == "asc" || token == "desc";
}

bool decode_limit(const std::string &token, std::size_t &out) {
    i64 value = 0;
    if (!decode_i64(token, value) || value < 1 || value > kFilterLimitMax) {
        return false;
    }
    out = static_cast<std::size_t>(value);
    return true;
}

}  // namespace lex
}  // namespace engine
