#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

void split_line(const char *input, Line *line) {
    line->count = 0;
    int index = 0;
    int length = (int)strlen(input);
    while (index < length && line->count < MAX_TOKENS) {
        while (index < length && is_space_char(input[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int start = index;
        while (index < length && !is_space_char(input[index])) {
            index += 1;
        }
        int span = index - start;
        if (span >= MAX_TOKEN_LEN) {
            span = MAX_TOKEN_LEN - 1;
        }
        memcpy(line->tokens[line->count], input + start, (size_t)span);
        line->tokens[line->count][span] = '\0';
        line->count += 1;
    }
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    long long sign = 1;
    int index = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (tok[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[index] != '\0') {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_LIMIT) {
            value = INT_LIMIT;
        }
        index += 1;
    }
    *out = sign * value;
    return 1;
}

int parse_ints(const Line *line, long long *values) {
    int index = 0;
    while (index < line->count) {
        if (!parse_int(line->tokens[index], &values[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int in_range(long long value, long long low, long long high) {
    if (value < low) {
        return 0;
    }
    if (value > high) {
        return 0;
    }
    return 1;
}
