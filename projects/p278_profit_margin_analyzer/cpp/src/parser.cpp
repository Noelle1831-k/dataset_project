#include "app.hpp"

#include <cctype>

namespace {

bool is_ascii_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

}  // namespace

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool parse_signed_int(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long parsed = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > MAX_MONEY) {
            return false;
        }
    }
    value = sign * parsed;
    return true;
}

bool parse_money(const std::string &text, long long minimum, long long &value) {
    long long parsed = 0;
    if (!parse_signed_int(text, parsed) || parsed < minimum || parsed > MAX_MONEY) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_positive_int(const std::string &text, long long &value) {
    long long parsed = 0;
    if (!parse_signed_int(text, parsed) || parsed <= 0 || parsed > MAX_MONEY) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > MAX_ID_LEN) {
        return false;
    }
    for (char ch : text) {
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_category(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_name(const std::string &text) {
    if (text.empty() || text.size() > MAX_NAME_LEN) {
        return false;
    }
    for (char ch : text) {
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}

ParsedCommand::ParsedCommand() : present(false) {}

ParsedCommand parse_command(const std::string &line) {
    ParsedCommand parsed;
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return parsed;
    }
    parsed.present = true;
    parsed.name = tokens[0];
    for (std::size_t index = 1; index < tokens.size(); index += 1) {
        parsed.args.push_back(tokens[index]);
    }
    return parsed;
}
