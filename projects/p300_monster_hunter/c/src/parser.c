#include "app.h"

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n' ||
               *cursor == '\v' || *cursor == '\f') {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return max_tokens + 1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' &&
               *cursor != '\n' && *cursor != '\v' && *cursor != '\f') {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int parse_integer(const char *token, long long *out) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > MAX_TOKEN_LEN) {
        return 0;
    }
    size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    const long long limit = 1000000000000000000LL;
    long long value = 0;
    for (size_t i = start; i < length; i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        long long digit = (long long)(ch - '0');
        if (value > (limit - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
    }
    *out = (token[0] == '-') ? -value : value;
    return 1;
}

int parse_args(char **tokens, int ntok, int count, long long *out) {
    if (ntok - 1 != count) {
        return 0;
    }
    for (int i = 1; i <= count; i++) {
        if (!parse_integer(tokens[i], &out[i - 1])) {
            return 0;
        }
    }
    return 1;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

void print_err(const char *code) {
    printf("ERR %s\n", code);
}
