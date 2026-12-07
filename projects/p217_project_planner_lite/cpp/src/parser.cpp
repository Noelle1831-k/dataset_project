#include "app.hpp"

using namespace std;

static bool digit_text(const string &text, size_t start) {
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size() && isspace((unsigned char)line[i])) {
        i += 1;
    }
    while (i < line.size()) {
        size_t start = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i += 1;
        }
    }
    return tokens;
}

bool is_int_token(const string &token) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    if (token.size() - start > 10) {
        return false;
    }
    return digit_text(token, start);
}

bool parse_integer(const string &token, long long &value) {
    if (!is_int_token(token)) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
    }
    long long result = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        result = result * 10 + (token[i] - '0');
    }
    value = negative ? -result : result;
    return true;
}

bool parse_bounded(const string &token, long long low, long long high, long long &value) {
    if (!parse_integer(token, value)) {
        return false;
    }
    return value >= low && value <= high;
}

bool valid_arity(const vector<string> &tokens, size_t expected) {
    return tokens.size() == expected;
}

string to_upper(string text) {
    for (size_t i = 0; i < text.size(); i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
    return text;
}

string to_lower(string text) {
    for (size_t i = 0; i < text.size(); i += 1) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
    return text;
}
