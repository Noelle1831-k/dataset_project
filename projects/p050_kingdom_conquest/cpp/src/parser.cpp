#include "app.hpp"

std::string trim(const std::string &text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end) {
        char ch = text[begin];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            begin += 1;
        } else {
            break;
        }
    }
    while (end > begin) {
        char ch = text[end - 1];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            end -= 1;
        } else {
            break;
        }
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool is_unsigned(const std::string &token) {
    if (token.empty()) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &token, int low, int high, int &value) {
    std::string body = token;
    long long sign = 1;
    if (body.empty()) {
        return false;
    }
    if (body[0] == '-') {
        sign = -1;
        body = body.substr(1);
    } else if (body[0] == '+') {
        body = body.substr(1);
    }
    if (!is_unsigned(body)) {
        return false;
    }
    long long total = 0;
    for (std::size_t index = 0; index < body.size(); index += 1) {
        total = total * 10 + (body[index] - '0');
        if (total > 1000000000LL) {
            return false;
        }
    }
    long long result = sign * total;
    if (result < low || result > high) {
        return false;
    }
    value = static_cast<int>(result);
    return true;
}

std::string parse_command(const std::string &token) {
    std::string name = token;
    for (std::size_t index = 0; index < name.size(); index += 1) {
        char ch = name[index];
        if (ch >= 'a' && ch <= 'z') {
            name[index] = static_cast<char>(ch - 32);
        }
    }
    const char *known[10] = {"INIT", "BUILD", "TRAIN", "TICK", "RAID",
                             "UNDO", "QUERY", "RANK", "STATS", "QUIT"};
    for (int index = 0; index < 10; index += 1) {
        if (name == known[index]) {
            return name;
        }
    }
    return std::string();
}

std::string lower_token(const std::string &token) {
    std::string result = token;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'A' && ch <= 'Z') {
            result[index] = static_cast<char>(ch + 32);
        }
    }
    return result;
}
