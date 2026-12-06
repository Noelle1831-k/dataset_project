#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

void copy_text(char *dst, const char *src, int capacity) {
    int length = (int)strlen(src);
    if (length >= capacity) {
        length = capacity - 1;
    }
    if (length > 0) {
        memcpy(dst, src, (size_t)length);
    }
    dst[length] = '\0';
}

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int length = (int)strlen(line);
    int index = 0;
    int count = 0;
    while (index < length) {
        while (index < length && is_space(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int start = index;
        while (index < length && !is_space(line[index])) {
            index += 1;
        }
        int span = index - start;
        if (span > MAX_TOKEN - 1) {
            span = MAX_TOKEN - 1;
        }
        if (count < max_tokens) {
            memcpy(tokens[count], line + start, (size_t)span);
            tokens[count][span] = '\0';
            count += 1;
        }
    }
    return count;
}

int parse_integer(const char *text, int *out) {
    int length = (int)strlen(text);
    if (length == 0) {
        return 0;
    }
    int start = 0;
    int negative = 0;
    if (text[0] == '-') {
        negative = 1;
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    long long value = 0;
    int digits = 0;
    for (int index = start; index < length; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (digits >= 9) {
            return 0;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
    }
    if (negative) {
        value = -value;
    }
    *out = (int)value;
    return 1;
}

int parse_bounded(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_integer(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_name(const char *text, int limit) {
    int length = (int)strlen(text);
    if (length < 1 || length > limit) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = text[index];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (letter || digit) {
            continue;
        }
        if (ch == '-' || ch == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

int valid_id(const char *text) {
    return valid_name(text, MAX_ID_LEN);
}

int valid_category(const char *text) {
    return valid_name(text, MAX_ID_LEN);
}
