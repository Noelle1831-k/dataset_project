#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return true;
    }
    if (ch == '\f' || ch == '\v') {
        return true;
    }
    return false;
}

int tokenize(char *line, char **tokens, int max) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *token, ll *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    const char *digits = token;
    if (token[0] == '-') {
        digits = token + 1;
    }
    size_t length = strlen(digits);
    if (length == 0 || length > 12) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        if (digits[index] < '0' || digits[index] > '9') {
            return false;
        }
        index += 1;
    }
    *out = strtoll(token, NULL, 10);
    return true;
}

bool parse_range(const char *token, ll low, ll high, ll *out) {
    ll value = 0;
    if (!parse_int(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool is_name(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 32) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return false;
        }
        index += 1;
    }
    return true;
}

ll floor_div(ll numerator, ll denominator) {
    ll rest = numerator % denominator;
    return (numerator - rest) / denominator;
}
