#include "app.h"
#include <ctype.h>

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t i = 0;
    size_t n = strlen(line);
    while (i < n) {
        while (i < n && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t used = 0;
        while (i < n && !isspace((unsigned char)line[i])) {
            if (used + 1 < MAX_TOKEN) {
                tokens[count][used] = line[i];
                used += 1;
            }
            i += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}

int parse_integer(const char *token, long long *out) {
    int index = 0;
    int negative = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long value = 0;
    int digits = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (digits >= 9) {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        digits += 1;
        index += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int valid_id(const char *token) {
    size_t length = 0;
    if (token == NULL) {
        return 0;
    }
    length = strlen(token);
    if (length == 0 || length > MAX_ID_LEN) {
        return 0;
    }
    char head = token[0];
    if (!((head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z'))) {
        return 0;
    }
    for (size_t i = 1; i < length; i += 1) {
        char ch = token[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

void lowercase_copy(char *dst, const char *src, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}
