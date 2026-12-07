#include "app.hpp"

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' ||
                                     line[pos] == '\r' || line[pos] == '\n')) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t' &&
               line[pos] != '\r' && line[pos] != '\n') {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool valid_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || upper || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool is_quit(const std::vector<std::string> &tokens) {
    return tokens.size() == 1 && tokens[0] == "QUIT";
}
