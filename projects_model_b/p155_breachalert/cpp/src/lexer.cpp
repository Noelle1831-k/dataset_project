#include "common.hpp"

#include <cctype>
#include <climits>

namespace engine {

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> parts;
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

std::optional<i64> parse_int(const std::string &text) {
    if (text.empty()) {
        return std::nullopt;
    }
    std::size_t index = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (index >= text.size()) {
        return std::nullopt;
    }
    i64 value = 0;
    while (index < text.size()) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            return std::nullopt;
        }
        const i64 digit = static_cast<i64>(ch - '0');
        if (value > (LLONG_MAX - digit) / 10) {
            return std::nullopt;
        }
        value = value * 10 + digit;
        index += 1;
    }
    return sign * value;
}

bool is_alnum_token(const std::string &text, std::size_t maximum) {
    if (text.empty() || text.size() > maximum) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!std::isalnum(ch)) {
            return false;
        }
    }
    return true;
}

std::optional<std::pair<std::string, std::string>> parse_assignment(
    const std::string &token) {
    const std::size_t position = token.find('=');
    if (position == std::string::npos || position == 0) {
        return std::nullopt;
    }
    const std::string value = token.substr(position + 1);
    if (value.empty()) {
        return std::nullopt;
    }
    return std::make_pair(token.substr(0, position), value);
}

std::optional<FilterPredicate> parse_filter(const std::string &token) {
    const std::vector<std::string> operators = {">=", "<=", ">", "<", "="};
    for (std::size_t i = 0; i < operators.size(); ++i) {
        const std::string &oper = operators[i];
        const std::size_t position = token.find(oper);
        if (position != std::string::npos && position > 0) {
            const std::string value = token.substr(position + oper.size());
            if (!value.empty()) {
                FilterPredicate predicate;
                predicate.key = token.substr(0, position);
                predicate.op = oper;
                predicate.text = value;
                return predicate;
            }
        }
    }
    return std::nullopt;
}

}  // namespace engine
