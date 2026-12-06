#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

std::vector<std::string> parser_tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r')) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t' && line[index] != '\r') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parser_parse_uint(const std::string& token, int low, int high, int& value) {
    if (token.empty()) {
        return false;
    }
    int parsed = 0;
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > high) {
            return false;
        }
    }
    if (parsed < low) {
        return false;
    }
    value = parsed;
    return true;
}

bool parser_valid_name(const std::string& token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        bool extra = ch == '_' || ch == '-' || ch == '.';
        if (!letter && !digit && !extra) {
            return false;
        }
    }
    return true;
}

int parser_parse_type(const std::string& token) {
    if (token == "2PT") {
        return 0;
    }
    if (token == "3PT") {
        return 1;
    }
    if (token == "FT") {
        return 2;
    }
    return -1;
}

int parser_parse_status(const std::string& token) {
    if (token == "all") {
        return 0;
    }
    if (token == "made") {
        return 1;
    }
    if (token == "missed") {
        return 2;
    }
    return -1;
}

int parser_parse_metric(const std::string& token) {
    if (token == "accuracy") {
        return 0;
    }
    if (token == "points") {
        return 1;
    }
    if (token == "volume") {
        return 2;
    }
    return -1;
}

bool parser_parse_shot(const std::vector<std::string>& tokens, ShotInput& out) {
    if (tokens.size() != 5) {
        return false;
    }
    if (!parser_valid_name(tokens[0]) || !parser_valid_name(tokens[1])) {
        return false;
    }
    int type = parser_parse_type(tokens[2]);
    int distance = 0;
    int made = 0;
    if (type < 0 || !parser_parse_uint(tokens[3], 0, 99, distance) || !parser_parse_uint(tokens[4], 0, 1, made)) {
        return false;
    }
    out.id = tokens[0];
    out.player = tokens[1];
    out.type = type;
    out.distance = distance;
    out.made = made;
    return true;
}
