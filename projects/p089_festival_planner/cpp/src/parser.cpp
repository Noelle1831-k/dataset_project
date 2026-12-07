#include "app.hpp"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current = "";
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (is_space(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += ch;
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

OptionalInt parse_int(const std::string &text) {
    OptionalInt result;
    result.ok = false;
    result.value = 0;
    if (text.empty()) {
        return result;
    }
    size_t index = 0;
    ll sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return result;
    }
    ll value = 0;
    while (index < text.size()) {
        char digit = text[index];
        if (digit < '0' || digit > '9') {
            return result;
        }
        value = value * 10 + (digit - '0');
        if (value > INT32_MAX_VALUE) {
            return result;
        }
        ++index;
    }
    result.ok = true;
    result.value = sign * value;
    return result;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 31) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool number = ch >= '0' && ch <= '9';
        if (!letter && !number && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_genre(const std::string &text) {
    static const char *genres[8] = {"classical", "electro", "folk", "hiphop",
                                    "jazz", "metal", "pop", "rock"};
    for (int i = 0; i < 8; ++i) {
        if (text == genres[i]) {
            return true;
        }
    }
    return false;
}

std::string upper_text(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}
