#include "app.h"

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool parse_integer(const char *text, long long *out, long long low, long long high) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *cursor = text;
    int sign = 1;
    if (*cursor == '-') {
        sign = -1;
        cursor++;
    } else if (*cursor == '+') {
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    long long value = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
        value = value * 10 + (*cursor - '0');
        if (value > high) {
            return false;
        }
        cursor++;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > MAX_ID_LEN) {
        return false;
    }
    if (!isalpha((unsigned char)text[0])) {
        return false;
    }
    size_t i;
    for (i = 1; text[i] != '\0'; i++) {
        char ch = text[i];
        if (isalnum((unsigned char)ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_metric(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > MAX_METRIC_LEN) {
        return false;
    }
    if (!isalpha((unsigned char)text[0])) {
        return false;
    }
    size_t i;
    for (i = 1; text[i] != '\0'; i++) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

void normalize_metric(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

void uppercase_command(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

bool arity_ok(int count, int expected) {
    return count == expected;
}
