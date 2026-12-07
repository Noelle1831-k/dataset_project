#include "common.hpp"

#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

namespace engine {

std::vector<std::string> split_line(const std::string& line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index])) != 0) {
            ++index;
        }
        const std::size_t start = index;
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index])) == 0) {
            ++index;
        }
        if (start < index) tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

ParsedLine parse_pairs(const std::vector<std::string>& tokens) {
    ParsedLine parsed;
    for (const std::string& token : tokens) {
        const std::size_t at = token.find('=');
        if (at == std::string::npos || at == 0 || at + 1 == token.size()) {
            return parsed;
        }
        const std::string key = token.substr(0, at);
        for (const auto& pair : parsed.pairs) {
            if (pair.first == key) return parsed;
        }
        parsed.pairs.emplace_back(key, token.substr(at + 1));
    }
    parsed.ok = true;
    return parsed;
}

std::optional<i64> parse_integer(const std::string& text, i64 lower, i64 upper) {
    if (text.empty() || text == "-") return std::nullopt;
    std::size_t index = text[0] == '-' ? 1 : 0;
    if (index == text.size()) return std::nullopt;
    i64 value = 0;
    for (; index < text.size(); ++index) {
        const char digit = text[index];
        if (digit < '0' || digit > '9') return std::nullopt;
        if (value > 1000000000000LL) return std::nullopt;
        value = value * 10 + (digit - '0');
    }
    if (text[0] == '-') value = -value;
    if (value < lower || value > upper) return std::nullopt;
    return value;
}

bool valid_id(const std::string& text) {
    if (text.empty() || text.size() > 16) return false;
    for (char character : text) {
        const bool letter = (character >= 'a' && character <= 'z') ||
                            (character >= 'A' && character <= 'Z');
        const bool digit = character >= '0' && character <= '9';
        if (!letter && !digit && character != '_' && character != '-') return false;
    }
    return true;
}

bool valid_status(const std::string& text) {
    return text == "no" || text == "wait" || text == "yes";
}

bool require_keys(const ParsedLine& parsed, const std::vector<std::string>& allowed) {
    if (!parsed.ok || parsed.pairs.size() != allowed.size()) return false;
    for (const std::string& key : allowed) {
        bool found = false;
        for (const auto& pair : parsed.pairs) found = found || pair.first == key;
        if (!found) return false;
    }
    return true;
}

}  // namespace engine
