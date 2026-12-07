#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) != 0) {
            pos += 1;
        }
        std::size_t start = pos;
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) == 0) {
            pos += 1;
        }
        if (start < pos) {
            tokens.push_back(line.substr(start, pos - start));
        }
    }
    return tokens;
}

bool parse_int(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= text.size() || text.size() - pos > 12) {
        return false;
    }
    long long acc = 0;
    for (std::size_t i = pos; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        acc = acc * 10 + (text[i] - '0');
        if (acc > INT_LIMIT) {
            return false;
        }
    }
    value = sign * acc;
    return true;
}

bool parse_nonneg(const std::string &text, long long &value) {
    long long parsed = 0;
    if (!parse_int(text, parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_id(const std::string &text, int &value) {
    long long parsed = 0;
    if (!parse_int(text, parsed)) {
        return false;
    }
    if (parsed <= 0 || parsed > INT_LIMIT) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_parent(const std::string &text, int &value) {
    if (text == "-") {
        value = 0;
        return true;
    }
    return parse_id(text, value);
}

bool valid_name(const std::string &text) {
    if (text.empty() || text.size() > 64) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        int code = static_cast<int>(text[i]);
        if (code < 33 || code > 126 || text[i] == '/') {
            return false;
        }
    }
    return true;
}

std::string command_of(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string word = tokens[0];
    for (std::size_t i = 0; i < word.size(); i += 1) {
        word[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(word[i])));
    }
    return word;
}
