#include "app.h"

#include <limits.h>

int split_tokens(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            index += 1;
            continue;
        }
        size_t start = index;
        while (index < length) {
            ch = line[index];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            index += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t width = index - start;
        if (width >= TOKEN_LEN) {
            width = TOKEN_LEN - 1;
        }
        memcpy(tokens[count], line + start, width);
        tokens[count][width] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[0] == '-' || text[0] == '+') {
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
        if (value > 2147483648LL) {
            return 0;
        }
        pos += 1;
    }
    if (sign < 0) {
        value = -value;
    }
    if (value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_field(const char *field) {
    return strcmp(field, "bpm") == 0 || strcmp(field, "pitch") == 0 ||
           strcmp(field, "gain") == 0 || strcmp(field, "dur") == 0;
}

int field_bounds(const char *field, int *low, int *high) {
    if (strcmp(field, "bpm") == 0) {
        *low = 40;
        *high = 300;
        return 1;
    }
    if (strcmp(field, "pitch") == 0) {
        *low = -24;
        *high = 24;
        return 1;
    }
    if (strcmp(field, "gain") == 0) {
        *low = 0;
        *high = 10000;
        return 1;
    }
    if (strcmp(field, "dur") == 0) {
        *low = 100;
        *high = 3600000;
        return 1;
    }
    return 0;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
