#include "app.h"

#include <ctype.h>

int split_fields(char *line, char *fields[], int max_fields) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_fields) {
            return -1;
        }
        fields[count] = cursor;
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

int parse_int_range(const char *text, long long low, long long high, long long *out) {
    if (text == NULL || *text == '\0' || strlen(text) > 11) {
        return 0;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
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
        if (value > 2000000000LL) {
            return 0;
        }
        pos += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_name(const char *text, size_t limit) {
    if (text == NULL || strlen(text) < 1 || strlen(text) > limit) {
        return 0;
    }
    const char *allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./-";
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (strchr(allowed, text[index]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int valid_prefix(const char *text) {
    if (text != NULL && strcmp(text, "*") == 0) {
        return 1;
    }
    return valid_name(text, FILE_LEN);
}

static int valid_token(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > TOKEN_LEN) {
        return 0;
    }
    const char *allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (strchr(allowed, text[index]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int parse_tokens(const char *raw, char tokens[MAX_TOKENS][TOKEN_LEN + 1]) {
    char buffer[256];
    size_t length = strlen(raw);
    if (length < 1 || length >= sizeof(buffer)) {
        return 0;
    }
    memcpy(buffer, raw, length + 1);
    int count = 0;
    char *start = buffer;
    while (true) {
        char *comma = strchr(start, ',');
        if (comma != NULL) {
            *comma = '\0';
        }
        if (!valid_token(start) || count >= MAX_TOKENS) {
            return 0;
        }
        memcpy(tokens[count], start, strlen(start) + 1);
        count += 1;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    return count >= MIN_TOKENS && count <= MAX_TOKENS;
}
