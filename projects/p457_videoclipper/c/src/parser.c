#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' ||
        ch == '\n' || ch == '\f' || ch == '\v';
}

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int stored = 0;
    int total = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (stored < max_tokens) {
            int length = 0;
            while (line[index] != '\0' && !is_space_char(line[index])) {
                if (length < TOKEN_MAX - 1) {
                    tokens[stored][length] = line[index];
                    length += 1;
                }
                index += 1;
            }
            tokens[stored][length] = '\0';
            stored += 1;
        } else {
            while (line[index] != '\0' && !is_space_char(line[index])) {
                index += 1;
            }
        }
        total += 1;
    }
    return total;
}

int valid_token(const char *value, size_t max_length) {
    size_t length = strlen(value);
    if (length == 0 || length > max_length) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = value[index];
        int alnum = (ch >= 'a' && ch <= 'z') ||
            (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '.' && ch != '-' && ch != ':') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_int(const char *text, long long *out) {
    size_t length = strlen(text);
    if (length == 0) {
        return 0;
    }
    long long sign = 1;
    size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= length) {
        return 0;
    }
    long long value = 0;
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > MAX_NUMBER) {
            return 0;
        }
        index += 1;
    }
    *out = sign * value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

void normalize_command(const char *token, char *out, size_t out_size) {
    size_t index = 0;
    while (token[index] != '\0' && index + 1 < out_size) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[index] = ch;
        index += 1;
    }
    out[index] = '\0';
}
