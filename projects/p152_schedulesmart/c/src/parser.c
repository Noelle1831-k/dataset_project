#include "app.h"

#define INT_LIMIT 2147483647LL

bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return ch == '\v' || ch == '\f';
}

bool is_lower_char(char ch) {
    return ch >= 'a' && ch <= 'z';
}

bool is_upper_char(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

void tokenize_line(const char *line, Tokens *out) {
    int length = (int)strlen(line);
    int index = 0;
    out->count = 0;
    while (index < length) {
        while (index < length && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
        char *dst = out->items[out->count];
        int used = 0;
        while (index < length && !is_space_char(line[index])) {
            if (used + 1 < MAX_TOKEN_LEN) {
                dst[used] = line[index];
                used += 1;
            }
            index += 1;
        }
        dst[used] = '\0';
        out->count += 1;
    }
}

bool parse_strict_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    long long value = 0;
    int digits = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!is_digit_char(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        digits += 1;
        index += 1;
    }
    if (digits == 0) {
        return false;
    }
    *out = (int)(sign * value);
    return true;
}

bool is_valid_id(const char *text) {
    int length = (int)strlen(text);
    if (length < 1 || length > 12) {
        return false;
    }
    if (!is_lower_char(text[0])) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        if (is_lower_char(ch) || is_digit_char(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool is_valid_name(const char *text) {
    int length = (int)strlen(text);
    if (length < 1 || length > 24) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        if (is_lower_char(ch) || is_upper_char(ch) || is_digit_char(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
