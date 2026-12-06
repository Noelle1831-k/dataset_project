#include "app.h"

static int is_blank(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *pos = line;
    while (*pos != '\0') {
        while (*pos != '\0' && is_blank(*pos)) {
            pos += 1;
        }
        if (*pos == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = pos;
        count += 1;
        while (*pos != '\0' && !is_blank(*pos)) {
            pos += 1;
        }
        if (*pos != '\0') {
            *pos = '\0';
            pos += 1;
        }
    }
    return count;
}

int parse_integer(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_MAX_VALUE) {
            return 0;
        }
        pos += 1;
    }
    *out = sign * value;
    return 1;
}

int parse_ranged(const char *text, int low, int high, int *out) {
    long long value = 0;
    if (!parse_integer(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int is_identifier(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

void upper_copy(const char *src, char *dst) {
    size_t i = 0;
    while (src[i] != '\0' && i < ID_MAX) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}
