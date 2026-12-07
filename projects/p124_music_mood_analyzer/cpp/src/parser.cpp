#include "app.hpp"

std::string upperCase(const std::string &text) {
    std::string result = text;
    for (int index = 0; index < (int)result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'a' && ch <= 'z') {
            result[index] = (char)(ch - 32);
        }
    }
    return result;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current = "";
    for (int index = 0; index < (int)line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t') {
            if (!current.empty()) {
                tokens.push_back(current);
                current = "";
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

bool parseInt(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long total = 0;
    int digits = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (long long)(ch - '0');
        digits += 1;
        if (digits > 12) {
            return false;
        }
    }
    out = (int)(sign * total);
    return true;
}

bool validId(const std::string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        int code = (int)text[index];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    std::string upper = upperCase(text);
    if (upper == "QUIT" || upper == "EOF") {
        return false;
    }
    return true;
}

bool validateTrackArgs(const std::vector<std::string> &tokens, Track &out, std::string &err) {
    if (tokens.size() != 6) {
        err = "ARG_COUNT";
        return false;
    }
    if (!validId(tokens[1])) {
        err = "BAD_ID";
        return false;
    }
    std::vector<int> values;
    for (int index = 2; index < 6; index += 1) {
        int parsed = 0;
        if (!parseInt(tokens[index], parsed)) {
            err = "BAD_INT";
            return false;
        }
        values.push_back(parsed);
    }
    if (values[0] < 30 || values[0] > 300) {
        err = "RANGE";
        return false;
    }
    for (int index = 1; index < 4; index += 1) {
        if (values[index] < 0 || values[index] > 100) {
            err = "RANGE";
            return false;
        }
    }
    out = Track(tokens[1], values[0], values[1], values[2], values[3]);
    err = "";
    return true;
}
