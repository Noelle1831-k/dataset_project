#include "app.hpp"

#include <cctype>

using namespace std;

static const size_t MAX_TOKEN = 24;

vector<string> split_line(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(line[index]);
        if (isspace(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(static_cast<char>(ch));
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool is_digit_text(const string &text) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    for (size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &token, int low, int high, int &out) {
    if (token.size() > MAX_TOKEN || !is_digit_text(token)) {
        return false;
    }
    bool negative = token[0] == '-';
    size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    long long value = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        value = value * 10 + static_cast<long long>(token[index] - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_pid(const string &token, string &out) {
    if (token.size() < 2 || token.size() > MAX_TOKEN) {
        return false;
    }
    if (token[0] != 'P') {
        return false;
    }
    string body = token.substr(1);
    for (size_t index = 0; index < body.size(); index += 1) {
        char ch = body[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    if (body.size() > 1 && body[0] == '0') {
        return false;
    }
    out = token;
    return true;
}

string upper_token(const string &token) {
    string result = token;
    for (size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}

string lower_token(const string &token) {
    string result = token;
    for (size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(tolower(static_cast<unsigned char>(result[index])));
    }
    return result;
}

bool arity(const vector<string> &tokens, size_t expected) {
    return tokens.size() == expected;
}
