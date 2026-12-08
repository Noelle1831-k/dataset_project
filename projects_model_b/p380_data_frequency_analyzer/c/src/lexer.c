#include "common.h"

size_t lex_tokenize(const char *line, LexLine *out) {
    size_t cursor = 0;
    out->count = 0;
    while (line[cursor] != '\0') {
        while (line[cursor] != '\0' &&
               isspace((unsigned char)line[cursor]) != 0) {
            cursor += 1;
        }
        if (line[cursor] == '\0') {
            break;
        }
        size_t length = 0;
        while (line[cursor] != '\0' &&
               isspace((unsigned char)line[cursor]) == 0) {
            if (out->count < LEX_TOKENS_MAX && length + 1 < LEX_TOKEN_MAX) {
                out->items[out->count][length] = line[cursor];
                length += 1;
            }
            cursor += 1;
        }
        if (out->count < LEX_TOKENS_MAX) {
            out->items[out->count][length] = '\0';
            out->count += 1;
        }
    }
    return out->count;
}

StatusCode lex_int(const char *token, int64_t *out) {
    bool negative = false;
    size_t digits = 0;
    size_t cursor = 0;
    if (token[0] == '-') {
        negative = true;
        cursor = 1;
    }
    if (token[cursor] == '\0') {
        return ST_BAD_ARG;
    }
    while (token[cursor] != '\0') {
        if (isdigit((unsigned char)token[cursor]) == 0) {
            return ST_BAD_ARG;
        }
        digits += 1;
        cursor += 1;
    }
    if (digits < 1 || digits > 10) {
        return ST_BAD_ARG;
    }
    int64_t magnitude = 0;
    for (size_t index = negative ? 1 : 0; token[index] != '\0'; index += 1) {
        magnitude = magnitude * 10 + (token[index] - '0');
    }
    int64_t value = negative ? -magnitude : magnitude;
    if (value < -DOM_MAX_VALUE || value > DOM_MAX_VALUE) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

bool lex_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_label(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !lower && !digit && ch != '_' && ch != '.' && ch != ':' &&
            ch != '-') {
            return false;
        }
    }
    return true;
}
