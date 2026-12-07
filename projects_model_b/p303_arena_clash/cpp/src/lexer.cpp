#include "common.hpp"

#include <limits>
#include <vector>

namespace engine {
namespace {

bool ascii_space(char character) {
    return character == ' ' || character == '\t' || character == '\n' ||
           character == '\r' || character == '\f' || character == '\v';
}

bool ascii_alpha(char character) {
    return (character >= 'a' && character <= 'z') ||
           (character >= 'A' && character <= 'Z');
}

bool ascii_digit(char character) {
    return character >= '0' && character <= '9';
}

char ascii_lower(char character) {
    if (character >= 'A' && character <= 'Z') {
        return static_cast<char>(character - 'A' + 'a');
    }
    return character;
}

char ascii_upper(char character) {
    if (character >= 'a' && character <= 'z') {
        return static_cast<char>(character - 'a' + 'A');
    }
    return character;
}

std::string lower_copy(std::string_view text) {
    std::string result(text);
    for (char& character : result) {
        character = ascii_lower(character);
    }
    return result;
}

std::string upper_copy(std::string_view text) {
    std::string result(text);
    for (char& character : result) {
        character = ascii_upper(character);
    }
    return result;
}

std::vector<std::string> split_tokens(const std::string& line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char character : line) {
        if (ascii_space(character)) {
            if (!current.empty()) {
                tokens.push_back(std::move(current));
                current.clear();
            }
        } else {
            current.push_back(character);
        }
    }
    if (!current.empty()) {
        tokens.push_back(std::move(current));
    }
    return tokens;
}

}  // namespace

const std::string* find_argument(const Arguments& args, std::string_view key) {
    for (const auto& entry : args) {
        if (entry.first == key) {
            return &entry.second;
        }
    }
    return nullptr;
}

std::string argument_or(const Arguments& args, std::string_view key,
                        const std::string& fallback) {
    for (const auto& entry : args) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    return fallback;
}

TokenizedLine tokenize(std::string line) {
    TokenizedLine result;
    const std::vector<std::string> parts = split_tokens(line);
    if (parts.empty()) {
        return result;
    }

    result.command = upper_copy(parts.front());
    for (char character : result.command) {
        if (!ascii_alpha(character)) {
            return {result.command, {}, "SYNTAX"};
        }
    }

    for (std::size_t index = 1; index < parts.size(); ++index) {
        const std::string& token = parts[index];
        std::size_t equal_count = 0;
        std::size_t equal_at = std::string::npos;
        for (std::size_t offset = 0; offset < token.size(); ++offset) {
            if (token[offset] == '=') {
                ++equal_count;
                equal_at = offset;
            }
        }
        if (equal_count != 1 || equal_at == 0 || equal_at + 1 == token.size()) {
            return {result.command, {}, "SYNTAX"};
        }

        const std::string key = lower_copy(
            std::string_view(token).substr(0, equal_at));
        const std::string value = token.substr(equal_at + 1);
        for (const auto& entry : result.arguments) {
            if (entry.first == key) {
                return {result.command, {}, "DUPLICATE_KEY"};
            }
        }
        result.arguments.emplace_back(key, value);
    }
    return result;
}

std::optional<std::string> check_keys(
    const Arguments& args, std::initializer_list<std::string_view> required,
    std::initializer_list<std::string_view> optional) {
    for (const auto& entry : args) {
        const std::string_view key(entry.first);
        bool permitted = false;
        for (std::string_view name : required) {
            if (key == name) {
                permitted = true;
                break;
            }
        }
        if (!permitted) {
            for (std::string_view name : optional) {
                if (key == name) {
                    permitted = true;
                    break;
                }
            }
        }
        if (!permitted) {
            return "UNKNOWN_KEY";
        }
    }

    for (std::string_view name : required) {
        if (find_argument(args, name) == nullptr) {
            return "ARGS";
        }
    }
    return std::nullopt;
}

ParsedInt parse_int(std::string_view raw, int low, int high) {
    while (!raw.empty() && ascii_space(raw.front())) {
        raw.remove_prefix(1);
    }
    while (!raw.empty() && ascii_space(raw.back())) {
        raw.remove_suffix(1);
    }
    if (raw.empty()) {
        return {std::nullopt, "BAD_INT"};
    }

    bool negative = false;
    if (raw.front() == '+' || raw.front() == '-') {
        negative = raw.front() == '-';
        raw.remove_prefix(1);
    }
    if (raw.empty()) {
        return {std::nullopt, "BAD_INT"};
    }

    bool saw_digit = false;
    bool previous_underscore = false;
    bool overflow = false;
    long long magnitude = 0;
    const long long maximum = std::numeric_limits<long long>::max();
    for (std::size_t index = 0; index < raw.size(); ++index) {
        const char character = raw[index];
        if (ascii_digit(character)) {
            saw_digit = true;
            previous_underscore = false;
            const int digit = character - '0';
            if (!overflow) {
                if (magnitude > (maximum - digit) / 10) {
                    overflow = true;
                } else {
                    magnitude = magnitude * 10 + digit;
                }
            }
        } else if (character == '_' && saw_digit && !previous_underscore &&
                   index + 1 < raw.size() && ascii_digit(raw[index + 1])) {
            previous_underscore = true;
        } else {
            return {std::nullopt, "BAD_INT"};
        }
    }
    if (!saw_digit || previous_underscore) {
        return {std::nullopt, "BAD_INT"};
    }
    if (overflow) {
        return {std::nullopt, "RANGE"};
    }

    const long long value = negative ? -magnitude : magnitude;
    if (value < static_cast<long long>(low) ||
        value > static_cast<long long>(high)) {
        return {std::nullopt, "RANGE"};
    }
    return {static_cast<int>(value), ""};
}

ParsedChoice parse_choice(std::string_view raw,
                          std::initializer_list<std::string_view> choices) {
    const std::string value = lower_copy(raw);
    for (std::string_view choice : choices) {
        if (value == choice) {
            return {value, ""};
        }
    }
    return {std::nullopt, "BAD_CHOICE"};
}

bool valid_slug(std::string_view raw, std::size_t maximum) {
    if (raw.empty() || raw.size() > maximum) {
        return false;
    }
    for (char character : raw) {
        if (!(character >= 'a' && character <= 'z') &&
            !ascii_digit(character) && character != '_') {
            return false;
        }
    }
    return true;
}

}  // namespace engine
