#include "app.h"

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = p;
        count++;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' &&
               *p != '\n') {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return count;
}

bool parse_int(const char *token, int *out) {
    if (token == NULL || *token == '\0') {
        return false;
    }
    const char *p = token;
    int sign = 1;
    if (*p == '-') {
        sign = -1;
        p++;
    } else if (*p == '+') {
        p++;
    }
    if (*p == '\0') {
        return false;
    }
    long long value = 0;
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return false;
        }
        value = value * 10 + (long long)(*p - '0');
        if (value > 2147483647LL) {
            return false;
        }
        p++;
    }
    value = value * (long long)sign;
    if (value < -2147483648LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool int_args(char *tokens[], int count, int expected, int *out) {
    if (count != expected) {
        return false;
    }
    int i;
    for (i = 0; i < count; i++) {
        if (!parse_int(tokens[i], &out[i])) {
            return false;
        }
    }
    return true;
}
