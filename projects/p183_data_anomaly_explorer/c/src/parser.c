#include "app.h"
#include <ctype.h>

int is_ascii_alnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return 0;
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int valid_ident(const char *token, int limit) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t length = strlen(token);
    if ((int)length > limit) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        if (is_ascii_alnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int valid_metric(const char *token) {
    if (token == NULL) {
        return 0;
    }
    if (strcmp(token, "*") == 0) {
        return 1;
    }
    return valid_ident(token, MAX_METRIC_LEN);
}

int parse_integer(const char *token, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long magnitude = 0;
    for (size_t i = start; token[i] != '\0'; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (magnitude <= 100000000000LL) {
            magnitude = magnitude * 10 + (ch - '0');
        }
    }
    *out = negative ? -magnitude : magnitude;
    return 1;
}

int in_value_range(long long value) {
    return value >= -VALUE_LIMIT && value <= VALUE_LIMIT;
}

long long trunc_div(long long num, long long den) {
    if (den <= 0) {
        return 0;
    }
    return num / den;
}

int parse_count(const char *token, long long *out) {
    long long value = 0;
    if (!parse_integer(token, &value)) {
        return 0;
    }
    if (value < 1 || value > 1000) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_bp(const char *token, long long *out) {
    long long value = 0;
    if (!parse_integer(token, &value)) {
        return 0;
    }
    if (value < 0 || value > MAX_BP) {
        return 0;
    }
    *out = value;
    return 1;
}
