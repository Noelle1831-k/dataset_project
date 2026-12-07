#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

ParseResult parse_integer(const std::string &text) {
    ParseResult result;
    result.ok = false;
    result.value = 0;
    if (text.size() == 0 || text.size() > 18) {
        return result;
    }
    std::size_t pos = 0;
    bool neg = false;
    if (text[0] == '+') {
        pos = 1;
    } else if (text[0] == '-') {
        neg = true;
        pos = 1;
    }
    if (pos >= text.size()) {
        return result;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return result;
        }
        value = value * 10 + (ch - '0');
        pos += 1;
    }
    if (neg) {
        value = -value;
    }
    result.ok = true;
    result.value = value;
    return result;
}

ParseResult parse_positive(const std::string &text) {
    ParseResult parsed = parse_integer(text);
    if (!parsed.ok || parsed.value <= 0) {
        return ParseResult{false, 0};
    }
    return parsed;
}

bool valid_id(const std::string &text) {
    if (text.size() < 1 || text.size() > static_cast<std::size_t>(MAX_TOKEN)) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_name(const std::string &text) {
    if (text.size() < 1 || text.size() > static_cast<std::size_t>(MAX_TOKEN)) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            return false;
        }
    }
    return true;
}
