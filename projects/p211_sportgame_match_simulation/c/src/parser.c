#include "app.h"

static bool digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

void copy_text(char *dst, size_t cap, const char *src) {
    size_t length = strlen(src);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

int split_line(const char *line, Tokens *tokens) {
    int index = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] == ' ' || line[index] == '\t' ||
               line[index] == '\r' || line[index] == '\n') {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int begin = index;
        while (line[index] != '\0' && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        if (tokens->count < TOKEN_MAX) {
            size_t length = (size_t)(index - begin);
            if (length > TOKEN_CAP - 1) {
                length = TOKEN_CAP - 1;
            }
            memcpy(tokens->items[tokens->count], line + begin, length);
            tokens->items[tokens->count][length] = '\0';
            tokens->count += 1;
        }
    }
    return tokens->count;
}

int parse_int(const char *token, int low, int high, int *out) {
    size_t start = 0;
    size_t length = strlen(token);
    if (length == 0) {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == length) {
        return 0;
    }
    for (size_t index = start; index < length; index += 1) {
        if (!digit_char(token[index])) {
            return 0;
        }
    }
    long value = strtol(token, NULL, 10);
    if (value < (long)low || value > (long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

bool name_valid(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > MAX_NAME_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alpha && !digit_char(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

void upper_copy(const char *src, char *dst, size_t cap) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        char ch = src[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[index] = ch;
        index += 1;
    }
    dst[index] = '\0';
}

bool list_contains(const char *const *items, int count, const char *key) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(items[index], key) == 0) {
            return true;
        }
    }
    return false;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
