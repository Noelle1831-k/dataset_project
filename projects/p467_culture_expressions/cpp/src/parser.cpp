#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string part;
    while (stream >> part) {
        tokens.push_back(part);
    }
    return tokens;
}

bool parse_uint(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    int result = 0;
    for (std::size_t pos = 0; pos < text.size(); pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (result > 100000) {
            return false;
        }
        result = result * 10 + (ch - '0');
    }
    if (result > 1000000) {
        return false;
    }
    value = result;
    return true;
}

bool valid_token(const std::string &text, std::size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (std::size_t pos = 0; pos < text.size(); pos += 1) {
        char ch = text[pos];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (pos == 0 && !alnum) {
            return false;
        }
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_id(const std::string &text) {
    return valid_token(text, 20);
}

bool valid_name(const std::string &text) {
    return valid_token(text, 20);
}

bool valid_title(const std::string &text) {
    return valid_token(text, 32);
}

bool valid_form(const std::string &text) {
    return text == "music" || text == "dance" || text == "art" || text == "story";
}

int field_index(const std::string &text) {
    if (text == "culture") {
        return 0;
    }
    if (text == "form") {
        return 1;
    }
    if (text == "title") {
        return 2;
    }
    if (text == "duration") {
        return 3;
    }
    if (text == "rating") {
        return 4;
    }
    return -1;
}

bool split_filter(const std::string &token, std::string &key, std::string &value) {
    std::size_t at = token.find('=');
    if (at == std::string::npos || at == 0 || at + 1 == token.size()) {
        return false;
    }
    key = token.substr(0, at);
    value = token.substr(at + 1);
    return true;
}
