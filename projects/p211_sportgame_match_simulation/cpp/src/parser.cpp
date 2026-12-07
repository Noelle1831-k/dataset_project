#include "app.hpp"

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    int index = 0;
    int length = (int)line.size();
    while (index < length) {
        while (index < length && (line[index] == ' ' || line[index] == '\t' ||
                                  line[index] == '\r' || line[index] == '\n')) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int begin = index;
        while (index < length && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        tokens.push_back(line.substr(begin, index - begin));
    }
    return tokens;
}

bool parse_int(const std::string &token, int low, int high, int &out) {
    if (token.size() == 0) {
        return false;
    }
    int start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == (int)token.size()) {
        return false;
    }
    for (int index = start; index < (int)token.size(); index += 1) {
        if (!is_digit(token[index])) {
            return false;
        }
    }
    long long value = 0;
    for (int index = start; index < (int)token.size(); index += 1) {
        value = value * 10 + (token[index] - '0');
        if (value > 1000000) {
            return false;
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = (int)value;
    return true;
}

bool valid_name(const std::string &token) {
    if (token.size() < 1 || token.size() > 12) {
        return false;
    }
    for (int index = 0; index < (int)token.size(); index += 1) {
        char ch = token[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alpha && !is_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string upper(const std::string &token) {
    std::string result = token;
    for (int index = 0; index < (int)result.size(); index += 1) {
        if (result[index] >= 'a' && result[index] <= 'z') {
            result[index] = (char)(result[index] - 'a' + 'A');
        }
    }
    return result;
}

bool contains(const std::vector<std::string> &table, const std::string &key) {
    for (int index = 0; index < (int)table.size(); index += 1) {
        if (table[index] == key) {
            return true;
        }
    }
    return false;
}

int clamp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool is_sport(const std::string &name) {
    return name == "SOCCER" || name == "BASKET" || name == "HOCKEY";
}
