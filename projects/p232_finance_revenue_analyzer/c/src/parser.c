#include "app.h"

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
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

bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_id_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (is_ascii_digit(ch)) {
        return true;
    }
    return ch == '_';
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > (size_t)MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!is_id_char(text[i])) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const char *text, long long *out) {
    size_t length = strlen(text);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    size_t digits = length - start;
    if (digits == 0 || digits > 16) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < length; i += 1) {
        if (!is_ascii_digit(text[i])) {
            return false;
        }
        value = value * 10 + (long long)(text[i] - '0');
    }
    if (value > MAX_MAGNITUDE) {
        return false;
    }
    *out = negative ? -value : value;
    return true;
}

bool parse_non_negative(const char *text, long long *out) {
    long long value = 0;
    if (!parse_integer(text, &value) || value < 0) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_positive(const char *text, long long *out) {
    long long value = 0;
    if (!parse_integer(text, &value) || value <= 0) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_category(const char *text) {
    if (strcmp(text, "product") == 0 || strcmp(text, "service") == 0) {
        return true;
    }
    if (strcmp(text, "subscription") == 0 || strcmp(text, "other") == 0) {
        return true;
    }
    return false;
}

void command_of(const char *text, char *out, size_t cap) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < cap) {
        out[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
    out[i] = '\0';
}

void copy_text(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}
