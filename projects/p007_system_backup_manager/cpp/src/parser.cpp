#include "app.hpp"

const char *ERR_ARGS = "ERR ARGS";
const char *ERR_RANGE = "ERR RANGE";
const char *ERR_DUP = "ERR DUP";
const char *ERR_NOTFOUND = "ERR NOTFOUND";
const char *ERR_KIND = "ERR KIND";
const char *ERR_STATE = "ERR STATE";
const char *ERR_SNAP = "ERR SNAP";
const char *ERR_CMD = "ERR CMD";

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' ||
                                   line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

std::string command_of(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string cmd = tokens[0];
    for (std::size_t i = 0; i < cmd.size(); ++i) {
        cmd[i] = static_cast<char>(std::toupper(cmd[i]));
    }
    return cmd;
}

bool valid_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 1000000000000000LL) {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
    }
    out = value;
    return true;
}

bool numeric_id(const std::string &token, char prefix, int &out) {
    if (token.size() < 2) {
        return false;
    }
    char head = token[0];
    if (std::toupper(head) != prefix) {
        return false;
    }
    long long value = 0;
    if (!valid_int(token.substr(1), value)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool clamp_limit(long long limit, int &out) {
    if (limit < MIN_LIMIT) {
        return false;
    }
    if (limit > MAX_LIMIT) {
        out = MAX_LIMIT;
        return true;
    }
    out = static_cast<int>(limit);
    return true;
}

bool valid_name(const std::string &name) {
    if (name.empty()) {
        return false;
    }
    return static_cast<int>(name.size()) <= MAX_NAME;
}

bool in_size_range(long long size) {
    if (size < 0) {
        return false;
    }
    return size <= MAX_SIZE;
}
