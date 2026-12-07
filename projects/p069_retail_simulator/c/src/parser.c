#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'
        || ch == '\f' || ch == '\v';
}

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0' || count >= max_tokens) {
            break;
        }
        size_t start = index;
        while (line[index] != '\0' && !is_space_char(line[index])) {
            index += 1;
        }
        size_t length = index - start;
        size_t copy = length < TOKEN_MAX - 1 ? length : TOKEN_MAX - 1;
        memcpy(tokens[count], line + start, copy);
        tokens[count][copy] = '\0';
        count += 1;
    }
    return count;
}

bool is_word(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 32) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(upper || lower || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

int parse_integer(const char *token, long long low, long long high,
                  long long *out) {
    if (token == NULL || token[0] == '\0') {
        return 1;
    }
    size_t start = 0;
    long long sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        start = 1;
    }
    if (token[start] == '\0') {
        return 1;
    }
    if (strlen(token + start) > 15) {
        return 2;
    }
    long long value = 0;
    for (size_t i = start; token[i] != '\0'; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 1;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        return 2;
    }
    *out = value;
    return 0;
}

const char *integer_error(int status) {
    if (status == 2) {
        return "ERR_RANGE";
    }
    return "ERR_INT";
}
