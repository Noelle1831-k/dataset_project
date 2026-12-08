#include "common.hpp"

#include <cctype>
#include <sstream>

namespace engine {

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string normalize_command(const std::string& token) {
    if (token.empty()) {
        return "";
    }
    for (unsigned char character : token) {
        if (!std::isalpha(character)) {
            return "";
        }
    }
    std::string command = token;
    for (char& character : command) {
        character = static_cast<char>(
            std::toupper(static_cast<unsigned char>(character)));
    }
    return command;
}

bool valid_id(const std::string& value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    unsigned char first = static_cast<unsigned char>(value.front());
    if (!std::isalpha(first)) {
        return false;
    }
    for (unsigned char character : value) {
        if (!std::isalnum(character) && character != '_' && character != '-') {
            return false;
        }
    }
    return true;
}

bool parse_kv(const std::vector<std::string>& tokens,
              std::map<std::string, std::string>& args, std::string& error) {
    for (const std::string& token : tokens) {
        std::size_t split = token.find('=');
        if (split == std::string::npos || split == 0
            || split == token.size() - 1
            || token.find('=', split + 1) != std::string::npos) {
            error = "BAD_SYNTAX";
            return false;
        }
        std::string key = token.substr(0, split);
        for (char& character : key) {
            character = static_cast<char>(
                std::tolower(static_cast<unsigned char>(character)));
        }
        if (args.count(key) != 0) {
            error = "DUP_ARG";
            return false;
        }
        args[key] = token.substr(split + 1);
    }
    return true;
}

bool parse_i64(const std::string& text, i64 low, i64 high, i64& value,
              std::string& error) {
    if (text.empty()) {
        error = "BAD_ARG";
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        ++index;
    }
    if (index == text.size()) {
        error = "BAD_ARG";
        return false;
    }
    unsigned long long magnitude = 0;
    bool overflow = false;
    for (; index < text.size(); ++index) {
        unsigned char character = static_cast<unsigned char>(text[index]);
        if (!std::isdigit(character)) {
            error = "BAD_ARG";
            return false;
        }
        if (magnitude > 1000000000000000ULL) {
            overflow = true;
        } else {
            magnitude = magnitude * 10ULL
                + static_cast<unsigned long long>(character - '0');
        }
    }
    if (overflow) {
        error = "OUT_OF_RANGE";
        return false;
    }
    i64 parsed = static_cast<i64>(magnitude);
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        error = "OUT_OF_RANGE";
        return false;
    }
    value = parsed;
    return true;
}

bool check_keys(const std::map<std::string, std::string>& args,
                const std::vector<std::string>& required,
                const std::vector<std::string>& allowed,
                std::string& error) {
    for (const std::string& key : required) {
        if (args.count(key) == 0) {
            error = "MISSING_ARG";
            return false;
        }
    }
    for (const auto& pair : args) {
        if (std::find(allowed.begin(), allowed.end(), pair.first)
            == allowed.end()) {
            error = "BAD_ARG";
            return false;
        }
    }
    return true;
}

}  // namespace engine
