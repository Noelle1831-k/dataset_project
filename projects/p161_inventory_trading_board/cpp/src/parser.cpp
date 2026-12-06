#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        bool space = ch == ' ' || ch == '\t' || ch == '\r' ||
                     ch == '\n' || ch == '\f' || ch == '\v';
        if (space) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parse_int(const std::string &token, ll &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t pos = 0;
    ll sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    ll result = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > 1000000000000000000LL) {
            return false;
        }
        pos += 1;
    }
    value = sign * result;
    return true;
}

bool bounded_int(const std::string &token, ll low, ll high, ll &value) {
    ll parsed = 0;
    if (!parse_int(token, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_word(const std::string &token) {
    if (token.empty() || token.size() > 64) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        unsigned char code = static_cast<unsigned char>(token[i]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

std::string lower_ascii(const std::string &text) {
    std::string result;
    result.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            result.push_back(static_cast<char>(ch + 32));
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

int compare_ids(const std::string &left, const std::string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}
