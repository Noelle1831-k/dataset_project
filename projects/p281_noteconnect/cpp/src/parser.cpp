#include "app.hpp"

#include <cctype>

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_strict_int(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
        if (token.size() == 1) {
            return false;
        }
    }
    long long parsed = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char current = token[index];
        if (current < '0' || current > '9') {
            return false;
        }
        int digit = current - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool parse_id(const std::string &token, int &value) {
    long long parsed = 0;
    if (!parse_strict_int(token, parsed) || parsed < 1 || parsed > 1000000000LL) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_score(const std::string &token, int &value) {
    long long parsed = 0;
    if (!parse_strict_int(token, parsed) || parsed < -1000 || parsed > 1000) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_positive(const std::string &token, int &value) {
    long long parsed = 0;
    if (!parse_strict_int(token, parsed) || parsed < 1 || parsed > 1000000LL) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool valid_text(const std::string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char current = token[index];
        bool letter = (current >= 'A' && current <= 'Z') || (current >= 'a' && current <= 'z');
        bool digit = current >= '0' && current <= '9';
        if (!letter && !digit && current != '_' && current != '-' && current != '.') {
            return false;
        }
    }
    return true;
}

bool parse_note_fields(const std::vector<std::string> &tokens, int &id, std::string &title,
                       std::string &tag, int &score, std::string &error) {
    if (!parse_id(tokens[0], id)) {
        error = "ERR ID";
        return false;
    }
    if (!valid_text(tokens[1])) {
        error = "ERR TITLE";
        return false;
    }
    if (!valid_text(tokens[2])) {
        error = "ERR TAG";
        return false;
    }
    if (!parse_score(tokens[3], score)) {
        error = "ERR SCORE";
        return false;
    }
    title = tokens[1];
    tag = tokens[2];
    return true;
}
