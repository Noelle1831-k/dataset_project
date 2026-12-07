#include "app.h"

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
    }
    return count;
}

int field_index(const char *text) {
    const char *names[] = {"PHYS", "CHEM", "BIO"};
    for (int i = 0; i < 3; ++i) {
        if (strcmp(text, names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *field_name(int code) {
    const char *names[] = {"PHYS", "CHEM", "BIO"};
    if (code >= 0 && code < 3) {
        return names[code];
    }
    return "ALL";
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length >= MAX_ID) {
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

int parse_bounded(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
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
        if (value > 1000000) {
            value = 1000000;
        }
        ++pos;
    }
    value *= sign;
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

void out_append(char *out, size_t cap, const char *fmt, ...) {
    size_t used = strlen(out);
    if (used >= cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out + used, cap - used, fmt, args);
    va_end(args);
}
