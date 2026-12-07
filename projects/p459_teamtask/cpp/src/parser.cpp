#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    if (text.size() - pos > 9) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = pos; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    value = value * sign;
    out = static_cast<int>(value);
    return true;
}

bool in_range(int value, int low, int high) {
    if (value < low) {
        return false;
    }
    return value <= high;
}

std::string to_upper(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 32);
        }
    }
    return result;
}

std::string parse_status(const std::string &text) {
    std::string upper = to_upper(text);
    if (upper == "TODO" || upper == "DOING" || upper == "REVIEW" || upper == "DONE") {
        return upper;
    }
    return "";
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch == '_' || ch == '-') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        return false;
    }
    return true;
}

std::string join_title(const std::vector<std::string> &tokens, std::size_t start) {
    std::string title;
    for (std::size_t i = start; i < tokens.size(); ++i) {
        if (i > start) {
            title += " ";
        }
        title += tokens[i];
    }
    return title;
}

bool split_command(const std::string &line, std::string &cmd, std::vector<std::string> &args) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return false;
    }
    cmd = to_upper(tokens[0]);
    args.assign(tokens.begin() + 1, tokens.end());
    return true;
}
