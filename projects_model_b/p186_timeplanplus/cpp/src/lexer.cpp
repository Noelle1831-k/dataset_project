#include "common.hpp"

namespace engine {

namespace {

bool is_separator(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f';
}

bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_ascii_alnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z') ||
           is_ascii_digit(ch);
}

}  // namespace

bool tokenize(const std::string& text, Pairs& out) {
    out.clear();
    std::size_t pos = 0;
    while (pos < text.size()) {
        while (pos < text.size() && is_separator(text[pos])) {
            ++pos;
        }
        if (pos >= text.size()) {
            break;
        }
        const std::size_t begin = pos;
        while (pos < text.size() && !is_separator(text[pos])) {
            ++pos;
        }
        const std::string word = text.substr(begin, pos - begin);
        const std::size_t equal = word.find('=');
        if (equal == std::string::npos ||
            word.find('=', equal + 1) != std::string::npos) {
            return false;
        }
        const std::string key = word.substr(0, equal);
        const std::string value = word.substr(equal + 1);
        if (key.empty() || value.empty() || out.find(key) != out.end()) {
            return false;
        }
        out.emplace(key, value);
    }
    return true;
}

std::optional<int> parse_bounded_int(const std::string& raw, int low, int high) {
    if (raw.empty()) {
        return std::nullopt;
    }
    long long value = 0;
    for (char ch : raw) {
        if (!is_ascii_digit(ch)) {
            return std::nullopt;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return std::nullopt;
        }
    }
    if (value < low) {
        return std::nullopt;
    }
    return static_cast<int>(value);
}

bool valid_id(const std::string& raw) {
    if (raw.empty() || raw.size() > 16) {
        return false;
    }
    for (char ch : raw) {
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_title(const std::string& raw) {
    if (raw.empty() || raw.size() > 24) {
        return false;
    }
    for (char ch : raw) {
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '.' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool contains_key(const Pairs& pairs, const std::string& key) {
    return pairs.find(key) != pairs.end();
}

bool has_keys(const Pairs& pairs,
              std::initializer_list<std::string_view> required,
              std::initializer_list<std::string_view> allowed) {
    for (std::string_view key : required) {
        bool found = false;
        for (const auto& item : pairs) {
            if (item.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    for (const auto& item : pairs) {
        bool permitted = false;
        for (std::string_view key : allowed) {
            if (item.first == key) {
                permitted = true;
                break;
            }
        }
        if (!permitted) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
