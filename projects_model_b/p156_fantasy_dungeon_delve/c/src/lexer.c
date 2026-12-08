#include "common.h"

int lex_split(char *line, TokenList *out) {
    size_t index = 0;
    out->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
        out->items[out->count] = &line[index];
        out->count += 1;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] != '\0') {
            line[index] = '\0';
            index += 1;
        }
    }
    return out->count;
}

void lex_upper_copy(const char *src, char *dst, size_t cap) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    while (src[index] != '\0' && index + 1 < cap) {
        dst[index] = (char)toupper((unsigned char)src[index]);
        index += 1;
    }
    dst[index] = '\0';
}

bool lex_parse_int(const char *token, int64_t *out) {
    const int64_t ceiling = 100000000000000000LL;
    size_t index = 0;
    int64_t value = 0;
    int digits = 0;
    bool negative = false;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    for (; token[index] != '\0'; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        digits += 1;
        if (value >= ceiling) {
            value = ceiling;
            continue;
        }
        value = value * 10 + (int64_t)(ch - '0');
        if (value > ceiling) {
            value = ceiling;
        }
    }
    if (digits == 0) {
        return false;
    }
    *out = negative ? -value : value;
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return false;
    }
    return value <= high;
}

bool lex_valid_id(const char *token) {
    size_t length = 0;
    size_t index = 0;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length < 1 || length > ID_MAX_LEN) {
        return false;
    }
    for (; index < length; index += 1) {
        char ch = token[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
