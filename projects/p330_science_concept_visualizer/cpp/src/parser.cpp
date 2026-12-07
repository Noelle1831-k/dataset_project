#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t start = 0;
    while (start < line.size() &&
           std::isspace(static_cast<unsigned char>(line[start]))) {
        start += 1;
    }
    if (start >= line.size() || line[start] == '#') {
        return tokens;
    }
    std::istringstream stream(line);
    std::string word;
    while (stream >> word) {
        if (word == "|") {
            continue;
        }
        tokens.push_back(word);
    }
    return tokens;
}

bool parse_int(const std::string &token, ll &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    ll sign = 1;
    if (token[index] == '+') {
        index += 1;
    } else if (token[index] == '-') {
        sign = -1;
        index += 1;
    }
    if (index >= token.size()) {
        return false;
    }
    ll value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<ll>(ch - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
        index += 1;
    }
    out = sign * value;
    return true;
}

bool is_word(const std::string &token, size_t max_len) {
    if (token.size() < 1 || token.size() > max_len) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(token[index]);
        if (std::isalnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool is_valid_id(const std::string &token) {
    return is_word(token, 24);
}

bool normalize_domain(const std::string &token, std::string &out) {
    std::string upper;
    for (size_t index = 0; index < token.size(); index += 1) {
        upper.push_back(static_cast<char>(
            std::toupper(static_cast<unsigned char>(token[index]))));
    }
    if (upper == "ATOM" || upper == "ECO" || upper == "CHEM" ||
        upper == "ASTRO") {
        out = upper;
        return true;
    }
    return false;
}

bool split_tags(const std::string &token, std::vector<std::string> &out) {
    out.clear();
    if (token == "-") {
        return true;
    }
    if (token.empty()) {
        return false;
    }
    std::vector<std::string> parts;
    size_t begin = 0;
    while (begin <= token.size()) {
        size_t comma = token.find(',', begin);
        if (comma == std::string::npos) {
            parts.push_back(token.substr(begin));
            break;
        }
        parts.push_back(token.substr(begin, comma - begin));
        begin = comma + 1;
    }
    if (parts.size() > 8) {
        return false;
    }
    std::set<std::string> seen;
    for (size_t index = 0; index < parts.size(); index += 1) {
        const std::string &part = parts[index];
        if (!is_word(part, 24)) {
            return false;
        }
        if (seen.count(part) > 0) {
            continue;
        }
        seen.insert(part);
        out.push_back(part);
    }
    return true;
}

bool int_in_range(const std::string &token, ll low, ll high, ll &value,
                  std::string &err) {
    ll parsed = 0;
    if (!parse_int(token, parsed)) {
        err = "BAD_NUM";
        return false;
    }
    if (parsed < low || parsed > high) {
        err = "BAD_RANGE";
        return false;
    }
    value = parsed;
    err.clear();
    return true;
}
