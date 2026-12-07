#include "app.hpp"

using namespace std;

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    int index = 0;
    int size = static_cast<int>(line.size());
    while (index < size) {
        while (index < size && is_space(line[index])) {
            index += 1;
        }
        if (index >= size) {
            break;
        }
        int start = index;
        while (index < size && !is_space(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const string &token, int upper, int &value) {
    value = 0;
    if (token.empty() || token.size() > 10) {
        return false;
    }
    long long number = 0;
    for (size_t index = 0; index < token.size(); index += 1) {
        if (!is_digit(token[index])) {
            return false;
        }
        number = number * 10 + (token[index] - '0');
        if (number > upper) {
            return false;
        }
    }
    value = static_cast<int>(number);
    return true;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (!(is_digit(ch) || is_alpha(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_line(const string &token) {
    if (token.empty() || token.size() > 8) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        if (!(is_digit(token[index]) || is_alpha(token[index]))) {
            return false;
        }
    }
    return true;
}

bool valid_mode(const string &token, bool allow_any) {
    if (allow_any && token == "*") {
        return true;
    }
    return token == "bus" || token == "train" || token == "taxi";
}

bool valid_range(int value, int low, int high) {
    return value >= low && value <= high;
}
