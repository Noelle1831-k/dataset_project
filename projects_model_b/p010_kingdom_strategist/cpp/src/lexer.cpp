#include "common.hpp"

namespace engine {
namespace {

bool is_space(char ch) {
    const unsigned char value = static_cast<unsigned char>(ch);
    return value == ' ' || value == '\t' || value == '\n' || value == '\v' ||
           value == '\f' || value == '\r' || (value >= 0x1c && value <= 0x1f);
}

std::vector<std::string> split_whitespace(const std::string& text) {
    std::vector<std::string> parts;
    std::size_t index = 0;
    while (index < text.size()) {
        while (index < text.size() && is_space(text[index])) {
            ++index;
        }
        if (index == text.size()) {
            break;
        }
        const std::size_t begin = index;
        while (index < text.size() && !is_space(text[index])) {
            ++index;
        }
        parts.push_back(text.substr(begin, index - begin));
    }
    return parts;
}

}  // namespace

bool Args::has(const std::string& key) const {
    return values.find(key) != values.end();
}

std::string Args::get_or(const std::string& key, const std::string& fallback) const {
    const auto found = values.find(key);
    if (found == values.end()) {
        return fallback;
    }
    return found->second;
}

ParseResult parse_line(const std::string& line) {
    std::size_t begin = 0;
    std::size_t end = line.size();
    while (begin < end && is_space(line[begin])) {
        ++begin;
    }
    while (end > begin && is_space(line[end - 1])) {
        --end;
    }
    const std::string text = line.substr(begin, end - begin);
    if (text.empty()) {
        return ParseResult{true, "BLANK", Args{}, ""};
    }

    const std::vector<std::string> parts = split_whitespace(text);
    const std::string& command = parts[0];
    if (command == "EXIT" || command == "QUIT") {
        if (parts.size() != 1) {
            return ParseResult{false, "", Args{}, "SYNTAX"};
        }
        return ParseResult{true, command, Args{}, ""};
    }

    Args decoded;
    for (std::size_t index = 1; index < parts.size(); ++index) {
        const std::string& item = parts[index];
        if (std::count(item.begin(), item.end(), '=') != 1) {
            return ParseResult{false, "", Args{}, "SYNTAX"};
        }
        const std::size_t equal = item.find('=');
        const std::string key = item.substr(0, equal);
        const std::string value = item.substr(equal + 1);
        if (key.empty() || value.empty() || decoded.has(key)) {
            return ParseResult{false, "", Args{}, "SYNTAX"};
        }
        decoded.values.emplace(key, value);
    }
    return ParseResult{true, command, decoded, ""};
}

std::optional<i64> decode_int(const std::string& raw) {
    if (raw.empty()) {
        return std::nullopt;
    }
    const std::size_t first_digit =
        (raw[0] == '+' || raw[0] == '-') ? static_cast<std::size_t>(1) : 0;
    if (first_digit == raw.size()) {
        return std::nullopt;
    }
    const std::size_t digits = raw.size() - first_digit;
    if (digits > 10) {
        return std::nullopt;
    }

    i64 magnitude = 0;
    for (std::size_t index = first_digit; index < raw.size(); ++index) {
        const char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return std::nullopt;
        }
        magnitude = magnitude * 10 + static_cast<i64>(ch - '0');
    }
    const i64 value = raw[0] == '-' ? -magnitude : magnitude;
    if (value < kIntMin || value > kIntMax) {
        return std::nullopt;
    }
    return value;
}

std::optional<i64> positive_arg(const Args& args, const std::string& key,
                                i64 maximum) {
    const auto found = args.values.find(key);
    if (found == args.values.end()) {
        return std::nullopt;
    }
    const std::optional<i64> value = decode_int(found->second);
    if (!value.has_value() || *value <= 0 || *value > maximum) {
        return std::nullopt;
    }
    return value;
}

std::optional<i64> nonnegative_arg(const Args& args, const std::string& key,
                                   i64 maximum) {
    const auto found = args.values.find(key);
    if (found == args.values.end()) {
        return std::nullopt;
    }
    const std::optional<i64> value = decode_int(found->second);
    if (!value.has_value() || *value < 0 || *value > maximum) {
        return std::nullopt;
    }
    return value;
}

bool has_all(const Args& args, const std::vector<std::string>& keys) {
    for (const std::string& key : keys) {
        if (!args.has(key)) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
