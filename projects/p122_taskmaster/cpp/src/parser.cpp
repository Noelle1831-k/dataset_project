#include "app.hpp"
#include <cctype>

namespace parser {
bool parse_int(const std::string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    if (text[0] == '-') {
        return false;
    }
    std::size_t index = 0;
    if (text[0] == '+') {
        index = 1;
        if (index == text.size()) {
            return false;
        }
    }
    int value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
        index += 1;
    }
    if (value < low) {
        return false;
    }
    out = value;
    return true;
}

bool is_name(const std::string &text) {
    if (text.empty() || text.size() > 20) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t begin = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(begin, index - begin));
    }
    return tokens;
}

bool is_mode(const std::string &text) {
    return text == "ALL" || text == "PENDING" || text == "SCHEDULED" ||
           text == "DONE" || text == "URGENT";
}

std::string status_token(int status) {
    if (status == 0) {
        return "PENDING";
    }
    if (status == 1) {
        return "SCHEDULED";
    }
    return "DONE";
}
}
